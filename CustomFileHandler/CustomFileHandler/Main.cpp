// CustomFileHandler.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "FileHandler.h"
#include "Decompresser.h"
#include "Compresser.h"
#include <chrono>

void read() {
    FileHandler f;
    f.open("compressed", 'r');
    unsigned int n;
    int i = 0;
    /*while (f.read(17, n)) {
        if (i != n) {
            std::cout << i << " ";
            std::cout << n << " ";
            return;
        }
        i++;
    }*/
    for (int i = 0; i < 11; i++) {
        f.read(1, n);
        std::cout << n << std::endl;
        f.read(12, n);
        std::cout << n << std::endl;
        f.read(12, n);
        std::cout << n << std::endl
            << std::endl;
    }
    f.close();
}

void write() {
    FileHandler f;
    f.open("original", 'w');
    /*for (int i = 0; i < 4069; i++) {
        f.write(1, 1);
        f.write(8, 1);
        f.write(8, 2);
        f.write(8, 3);

        f.write(1, 1);
        f.write(8, 4);
        f.write(8, 5);
        f.write(8, 6);

        f.write(1, 0);
        f.write(12, 4092);
        f.write(12, 10);
    }*/

    for (int i = 0; i < 20000; i++) {
        f.write(17, 0);
    }
    f.close();
}

int main()
{
    //write();
    //Decompresser d("compressed", "decompressed");
    //d.run();
    Compresser c("original", "compressed");
    c.run();
    //read();
    std::cout << "Done!\n";
}