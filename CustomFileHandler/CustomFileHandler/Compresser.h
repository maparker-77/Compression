#pragma once

#include <string>
#include "FileHandler.h"

class Compresser
{
public:
	Compresser(std::string, std::string);
	bool run();

private:
	unsigned char buffer[8192];
	int bufferStart;
	int remainingBytesInBuffer;
	bool readFromBuffer(int, unsigned char&);
	int findLongestRepeatedSubtring(int&);
	int countSameCharacters(int);
	void readByte();
	FileHandler readFile;
	FileHandler writeFile;
};

