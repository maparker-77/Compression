#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <thread>

class FileHandler
{

public:
	FileHandler();
	FileHandler(int);
	~FileHandler();
	bool write(unsigned short, unsigned int);
	bool read(unsigned short, unsigned int&);
	bool forceWrite();
	bool open(std::string, char);
	bool close();
	bool isOpen();

private:
	unsigned char* buffer;
	unsigned char* secondaryBuffer;
	bool secondaryBufferLock;
	unsigned short bufferSize;
	unsigned short incompleteBufferSize;
	unsigned short secondaryIncompleteBufferSize;
	char fileMode;
	unsigned short bitOffset;
	unsigned short byteOffset;
	std::ofstream writeFile;
	std::ifstream readFile;
	void updateBuffer();
	void writeSecondaryBuffer();
};

