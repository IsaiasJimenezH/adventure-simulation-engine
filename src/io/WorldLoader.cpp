//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/io/WorldLoader.h"  
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>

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

    void validateRoomExists(const World& world, const std::string& roomId, const std::string& context) {
        if (!world.roomExists(roomId)) {
            throw std::runtime_error("Referenced room does not exist. " + context);
        }
    }
}

World WorldLoader::loadWorld(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open world file: " + path);
    }

    World world;
    std::string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }
        if (line.empty()) {
            continue;
        }

        const auto parts = split(line);
        const std::string context = "Line " + std::to_string(lineNumber) + ": " + line;

        if (parts.empty()) {
            continue;
        }

        if (parts[0] == "ROOM") {
            if (parts.size() != 4) {
                throw std::runtime_error("Invalid ROOM format. " + context);
            }

            world.addRoom(Room(parts[1], parts[2], parts[3]));
        }
        else if (parts[0] == "START") {
            if (parts.size() != 2) {
                throw std::runtime_error("Invalid START format. " + context);
            }

            world.setStartRoom(parts[1]);
        }
        else if (parts[0] == "EXIT") {
            if (parts.size() != 4) {
                throw std::runtime_error("Invalid EXIT format. " + context);
            }

            const std::string& sourceRoomId = parts[1];
            const std::string& direction = parts[2];
            const std::string& targetRoomId = parts[3];

            validateRoomExists(world, sourceRoomId, context);
            validateRoomExists(world, targetRoomId, context);

            Room* room = world.findRoomById(sourceRoomId);
            room->addExit(direction, targetRoomId);
        }
        else {
            throw std::runtime_error("Unknown world instruction. " + context);
        }
    }
    world.startRoom();
    return world;
}