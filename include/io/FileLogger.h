//
// Created by N00187099 on 29/5/2026.
//

#ifndef PROYECTO02_FILELOGGER_H
#define PROYECTO02_FILELOGGER_H

#include"io/ILogger.h"
#include<fstream>
#include"exceptions/FileException.h"
class FileLogger :public ILogger{
private:
    std::ofstream logFile;
    public:
   explicit FileLogger(const std::string& path);
    void log(const std::string &) override;
};


#endif //PROYECTO02_FILELOGGER_H
