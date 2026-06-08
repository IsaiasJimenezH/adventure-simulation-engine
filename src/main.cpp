//
// Created by Isaías Jiménez Herrera on 24/5/26.
//
#include"io/FileLogger.h"
#include<iostream>
int main() {

    try {
        FileLogger logger("../data/logFile.txt");
        logger.log("Hello World!");
    }catch (FileException& e) {
        std::cerr << e.what() << std::endl;
    }


    return 0;
}