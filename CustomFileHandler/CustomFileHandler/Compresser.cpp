#include "Compresser.h"

Compresser::Compresser(std::string readFileName, std::string writeFileName) {
	readFile.open(readFileName, 'r');
	writeFile.open(writeFileName, 'w');
	for (int i = 0; i < 8192; i++) {
		buffer[i] = 0;
	}
	bufferStart = 0;
	remainingBytesInBuffer = 8192;
}

int Compresser::countSameCharacters(int startIndex) {
	unsigned char c1;
	unsigned char c2;
	for (int i = 0; i < remainingBytesInBuffer - 4096; i++) {
		readFromBuffer(i + startIndex, c1);
		readFromBuffer(i + 4096, c2);
		if (c1 != c2) {
			return i;
		}
	}
	return remainingBytesInBuffer - 4096;
}

// finds the longest prefix that appears as a substring in the dictionary
int Compresser::findLongestRepeatedSubtring(int& index) {
	// we will build a suffix tree on the buffer up to the length of remainingBytesInBuffer
	// then we will search the suffix tree for the longest prefix starting at 4096, where the substring starts before 4096
	int longestLength = 0;
	for (int i = 0; i < 4096; i++) {
		int length = countSameCharacters(i);
		if (length > longestLength) {
			longestLength = length;
			index = i;
		}
	}

	return longestLength;
}

// reads the character from the dictionary at the provided index
// returns false if the index is outside the given buffer
bool Compresser::readFromBuffer(int index, unsigned char& b) {
	if (remainingBytesInBuffer <= index) {
		return false;
	}
	b = buffer[(index + bufferStart) % 8192];
	return true;
}

// reads a byte from the decompressed file into the buffer
void Compresser::readByte() {
	unsigned int b;
	if (readFile.read(8, b)) {
		buffer[bufferStart] = b;
		bufferStart++;
		bufferStart = bufferStart % 8192;
	}
	else {
		bufferStart++;
		remainingBytesInBuffer--;
	}
}

// runs the decompression algorithm
bool Compresser::run() {
	if (!readFile.isOpen() || !writeFile.isOpen()) {
		return false;
	}

	for (int i = 0; i < 4096; i++) {
		readByte();
	}

	while (true) {
		int index = 0;
		int length = findLongestRepeatedSubtring(index);

		// encode the next 3 bytes as a literal
		if (length <= 3) {
			unsigned char nextByte;
			if (!readFromBuffer(4096, nextByte)) {
				break;
			}
			writeFile.write(1, 1);
			writeFile.write(8, nextByte);
			if (!readFromBuffer(4097, nextByte)) {
				break;
			}
			writeFile.write(8, nextByte);
			if (!readFromBuffer(4098, nextByte)) {
				break;
			}
			writeFile.write(8, nextByte);
			readByte();
			readByte();
			readByte();
		}

		// a repeated substring was found so we encode it as repeated data
		else {
			writeFile.write(1, 0);
			writeFile.write(12, index);
			writeFile.write(12, length);
			for (int i = 0; i < length; i++) {
				readByte();
			}
		}
	}

	writeFile.close();
	readFile.close();
	return true;
}