//
// Created by N00187099 on 29/5/2026.
//

#include "../../include/exceptions/FileException.h"

FileException::FileException(const std::string& message) : std::runtime_error(message) {}