#include "FileHandler.h"

// create a new FileHandler object with a buffer size of 4096
FileHandler::FileHandler() {
	buffer = new unsigned char[4096];
	secondaryBuffer = new unsigned char[4096];
	bufferSize = 4096;
	for (int i = 0; i < bufferSize; i++) {
		buffer[i] = 0;
		secondaryBuffer[i] = 0;
	}
	secondaryBufferLock = false;
}

// create a new FileHandler object with given buffer size
FileHandler::FileHandler(int buffersize) {
	buffer = new unsigned char[buffersize];
	secondaryBuffer = new unsigned char[bufferSize];
	bufferSize = buffersize;
	for (int i = 0; i < bufferSize; i++) {
		buffer[i] = 0;
		secondaryBuffer[i] = 0;
	}
	secondaryBufferLock = false;
}

// destroy FileHandler object and clean memory
FileHandler::~FileHandler() {
	while (secondaryBufferLock) {
		std::this_thread::yield();
	}
	delete[] buffer;
	delete[] secondaryBuffer;
}

// returns true if the file is open
bool FileHandler::isOpen() {
	return (readFile.is_open() || writeFile.is_open());
}

// write the provided number of bits to the file from the data variable
bool FileHandler::write(unsigned short numberOfBits, unsigned int data) {
	if (fileMode == 'r' || !writeFile.is_open() || numberOfBits > 32) {
		return false;
	}

	data = data & (0xFFFFFFFF >> (32 - numberOfBits));
	while (numberOfBits != 0) {
		char byteData;
		byteData = data;
		byteData = byteData << bitOffset;
		data = data >> (8 - bitOffset);
		buffer[byteOffset] = buffer[byteOffset] | byteData;
		if (numberOfBits < 8 - bitOffset) {
			bitOffset += numberOfBits;
			numberOfBits = 0;
		}
		else {
			numberOfBits -= (8 - bitOffset);
			bitOffset = 0;
			byteOffset++;
			if (byteOffset == bufferSize) {
				while (secondaryBufferLock) {
					std::this_thread::yield();
				}
				std::swap(buffer, secondaryBuffer);
				secondaryBufferLock = true;
				std::thread writeThread(&FileHandler::writeSecondaryBuffer, this);
				writeThread.detach();
				byteOffset = 0;
			}
		}
	}
	return true;
}

// read the provided number of bits from the file into the data variable
bool FileHandler::read(unsigned short numberOfBits, unsigned int& data) {
	if (fileMode == 'w' || !readFile.is_open()) {
		return false;
	}

	int dataBitOffset = 0;
	unsigned int mask = 0xFFFFFFFF >> (32 - numberOfBits);
	data = 0;

	if (byteOffset == bufferSize) {
		while (secondaryBufferLock) {
			std::this_thread::yield();
		}
		std::swap(incompleteBufferSize, secondaryIncompleteBufferSize);
		std::swap(buffer, secondaryBuffer);
		secondaryBufferLock = true;
		std::thread readThread(&FileHandler::updateBuffer, this);
		readThread.detach();
		byteOffset = 0;
		bitOffset = 0;
	}

	while (numberOfBits != 0) {
		if (byteOffset >= incompleteBufferSize) {
			return false;
		}
		unsigned int byteData = (buffer[byteOffset] >> bitOffset) & 0x000000FF;
		if (numberOfBits >= 8 - bitOffset) {
			data = data | (byteData << dataBitOffset);
			dataBitOffset += (8 - bitOffset);
			numberOfBits -= (8 - bitOffset);
			bitOffset = 0;
			byteOffset++;
			if (byteOffset == bufferSize) {
				while (secondaryBufferLock) {
					std::this_thread::yield();
				}
				std::swap(incompleteBufferSize, secondaryIncompleteBufferSize);
				std::swap(buffer, secondaryBuffer);
				secondaryBufferLock = true;
				std::thread readThread(&FileHandler::updateBuffer, this);
				readThread.detach();
				byteOffset = 0;
			}
		}
		else {
			data = data | (byteData << dataBitOffset);
			bitOffset += numberOfBits;
			numberOfBits = 0;
		}
	}
	data = data & mask;
	return true;
}

// update the read buffer to include the next segment of the file
void FileHandler::updateBuffer() {
	readFile.read((char*)secondaryBuffer, bufferSize);
	secondaryIncompleteBufferSize = readFile.gcount();
	secondaryBufferLock = false;
}

// force the buffer to be written to the file
void FileHandler::writeSecondaryBuffer() {
	writeFile.write((char*)secondaryBuffer, bufferSize);
	for (int i = 0; i < bufferSize; i++) {
		secondaryBuffer[i] = 0;
	}
	secondaryBufferLock = false;
}

// force the buffer to be written to the file
bool FileHandler::forceWrite() {
	if (fileMode == 'r' || !writeFile.is_open()) {
		return false;
	}

	while (secondaryBufferLock) {
		std::this_thread::yield();
	}
	if (bitOffset == 0) {
		writeFile.write((char*)buffer, byteOffset);
	}
	else {
		writeFile.write((char*)buffer, byteOffset + 1);
	}
	for (int i = 0; i < bufferSize; i++) {
		buffer[i] = 0;
	}
	byteOffset = 0;
	bitOffset = 0;
	writeFile.flush();
	return true;
}

// open the given filepath in the provided mode
// return true on success, false on failure
bool FileHandler::open(std::string fileName, char mode) {
	fileMode = mode;
	if (fileMode == 'r') {
		readFile.open(fileName, std::ios::binary);
		bitOffset = 0;
		byteOffset = bufferSize;
		secondaryBufferLock = true;
		std::thread readThread(&FileHandler::updateBuffer, this);
		readThread.detach();
	}
	else if (fileMode == 'w') {
		writeFile.open(fileName, std::ios::binary);
		bitOffset = 0;
		byteOffset = 0;
	}
	else {
		return false;
	}
	return true;
}

// close the file
bool FileHandler::close() {
	if (fileMode == 'r') {
		if (!readFile.is_open()) {
			return false;
		}
		while (secondaryBufferLock) {
			std::this_thread::yield();
		}
		readFile.close();
	}
	else {
		if (!writeFile.is_open()) {
			return false;
		}
		forceWrite();
		writeFile.close();
	}
	return true;
}