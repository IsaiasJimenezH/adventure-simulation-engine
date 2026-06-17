//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_GAMEEXCEPTION_H
#define PROYECTO02_GAMEEXCEPTION_H

#include <stdexcept>
#include <string>

class GameException : public std::runtime_error {
public:
    explicit GameException(const std::string& message);
};


#endif //PROYECTO02_GAMEEXCEPTION_H