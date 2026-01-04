#pragma once

#include "FileHandler.h"
#include <string>

class Decompresser
{
public:
	Decompresser(std::string, std::string);
	bool run();

private:
	unsigned char buffer[4096];
	int bufferStart;
	unsigned char readFromBuffer(int);
	void writeByte(unsigned char);
	FileHandler readFile;
	FileHandler writeFile;
};

