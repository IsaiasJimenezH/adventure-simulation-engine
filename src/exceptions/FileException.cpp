//
// Created by N00187099 on 29/5/2026.
//

#include "../../include/exceptions/FileException.h"

FileException::FileException(const std::string& message):invalid_argument(message), message(message) {
}

const char * FileException::what() const noexcept {
    return message.c_str();
}
