//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/exceptions/GameException.h"

GameException::GameException(const std::string& message): std::runtime_error(message) {}