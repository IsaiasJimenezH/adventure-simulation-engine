//
// Created by N00187099 on 29/5/2026.
//

#ifndef PROYECTO02_FILEEXCEPTION_H
#define PROYECTO02_FILEEXCEPTION_H

#include<stdexcept>
#include <string>

class FileException :public std::invalid_argument {
protected:
    std::string message;
public:
    explicit FileException(const std::string& message);
    [[nodiscard]] const char * what () const noexcept override;


};


#endif //PROYECTO02_FILEEXCEPTION_H
