//
// Created by Isaías Jiménez Herrera on 25/5/26.
//
#include"../../include/io/FileLogger.h"

FileLogger::FileLogger(const std::string& path) {
    logFile.open(path);
    if (!logFile.is_open()) {
        throw FileException("File couldnt be found");
    }
}

void FileLogger::log(const std::string & mes) {
if (!logFile.is_open()) {
    throw FileException("File couldnt be opened");

}
    logFile << mes<<std::endl;

}
