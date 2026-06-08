//
// Created by Isaías Jiménez Herrera on 25/5/26.
//
#include"../../include/io/FileLogger.h"

FileLogger::FileLogger(const std::string& path) {
    logFile.open(path);
    if (!logFile.is_open()) {}
}

void FileLogger::log(const std::string & mes) {

}
