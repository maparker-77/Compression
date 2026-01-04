#include "Decompresser.h"

Decompresser::Decompresser(std::string readFileName, std::string writeFileName) {
	readFile.open(readFileName, 'r');
	writeFile.open(writeFileName, 'w');
	for (int i = 0; i < 4096; i++) {
		buffer[i] = 0;
	}
	bufferStart = 0;
}

// reads the character from the dictionary at the provided index
unsigned char Decompresser::readFromBuffer(int index) {
	return buffer[(index + bufferStart) % 4096];
}

// writes a byte to the decompressed file and updates the dictionary
void Decompresser::writeByte(unsigned char b) {
	writeFile.write(8, b);
	buffer[bufferStart] = b;
	bufferStart++;
	bufferStart = bufferStart % 4096;
	//buffer[(bufferStart + 4095) % 4096] = b;
}

// runs the decompression algorithm
bool Decompresser::run() {

	if (!readFile.isOpen() || !writeFile.isOpen()) {
		return false;
	}

	unsigned int n;
	while (true) {

		if (!readFile.read(1, n)) {
			break;
		}
		
		// the first bit is 0 se we will we will look up repeated data in the dictionary
		if (n == 0) {
			int index;
			int length;
			if (!readFile.read(12, n)) {
				break;
			}
			index = n;
			if (!readFile.read(12, n)) {
				break;
			}
			length = n;
			if (length == 0) {
				length = 4096;
			}
			for (int i = 0; i < length; i++) {
				unsigned char b;
				b = readFromBuffer(index);
				writeByte(b);
			}
		}

		// the first bit is 1 so the next 3 bytes are literals
		else {
			if (!readFile.read(8, n)) {
				break;
			}
			writeByte(n);
			if (!readFile.read(8, n)) {
				break;
			}
			writeByte(n);
			if (!readFile.read(8, n)) {
				break;
			}
			writeByte(n);
		}
	}

	writeFile.close();
	readFile.close();
	return true;
}