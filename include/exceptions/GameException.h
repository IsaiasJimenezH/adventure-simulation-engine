//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_GAMEEXCEPTION_H
#define PROYECTO02_GAMEEXCEPTION_H

#include<stdexcept>
class GameException:public std::runtime_error {
protected:
    std::string message;
public:
    explicit GameException(const std::string& message);
    const char * what () const noexcept override;
};


#endif //PROYECTO02_GAMEEXCEPTION_H