//
// Created by Isaías Jiménez Herrera on 16/6/26.
//

#include "../../include/io/ItemLoader.h"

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

std::vector<Item> ItemLoader::loadItems(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw FileException("Cannot open items file: " + path);
    }

    std::vector<Item> items;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        if (line.empty()) {
            continue;
        }

        const auto parts = split(line);

        if (parts.size() != 5 || parts[0] != "ITEM") {
            throw GameException(
                "Invalid ITEM format at line " + std::to_string(lineNumber) +
                ". Expected: ITEM;id;name;type;roomId"
            );
        }

        items.emplace_back(parts[1], parts[2], parts[3], parts[4]);
    }

    if (items.empty()) {
        throw GameException("Items file does not contain any item: " + path);
    }

    return items;
}