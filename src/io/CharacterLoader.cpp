//
// Created by Isaías Jiménez Herrera on 16/6/26.
//

#include "../../include/io/CharacterLoader.h"

#include "exceptions/FileException.h"
#include "exceptions/GameException.h"

#include <fstream>
#include <sstream>
#include <vector>

namespace {
    std::vector<std::string> split(const std::string& text, char delimiter = ';') {
        std::vector<std::string> parts;
        std::stringstream stream(text);
        std::string item;

        while (std::getline(stream, item, delimiter)) {
            parts.push_back(item);
        }

        return parts;
    }
}

Character CharacterLoader::loadCharacter(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw FileException("Cannot open character file: " + path);
    }

    std::string line;

    if (!std::getline(file, line)) {
        throw GameException("Character file is empty: " + path);
    }

    const auto parts = split(line);

    if (parts.size() != 4 || parts[0] != "CHARACTER") {
        throw GameException("Invalid CHARACTER format. Expected: CHARACTER;name;health;startRoomId");
    }

    int health = 0;

    try {
        health = std::stoi(parts[2]);
    }
    catch (...) {
        throw GameException("Invalid character health value: " + parts[2]);
    }

    return Character(parts[1], health, parts[3]);
}