//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/exceptions/GameException.h"
GameException::GameException(const std::string& message):runtime_error(message), message(message) {
}

const char * GameException::what() const noexcept {
    return message.c_str();
}