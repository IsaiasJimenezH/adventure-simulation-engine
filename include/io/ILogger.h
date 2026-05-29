//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_ILOGGER_H
#define PROYECTO02_ILOGGER_H

#include<iostream>
class ILogger {
public:
    virtual ~ILogger()=default;
    virtual void log(const std::string&) = 0;
};


#endif //PROYECTO02_ILOGGER_H