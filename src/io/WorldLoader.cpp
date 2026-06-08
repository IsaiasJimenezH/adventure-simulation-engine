//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/io/WorldLoader.h"  
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>

static std::vector<std::string> split(const std::string& s, char d = ';') {
    std::vector<std::string> r; std::stringstream ss(s); std::string item;
    while (getline(ss, item, d)) r.push_back(item);
    return r;
}

World WorldLoader::loadWorld(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open world file");

    World world;
    std::string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        auto p = split(line);

        if (p[0] == "ROOM" && p.size() >= 4) {
            world.addRoom(Room(p[1], p[2], p[3]));
        }
        else if (p[0] == "START" && p.size() >= 2) {
            world.setStartRoom(p[1]);
        }
        else if (p[0] == "EXIT" && p.size() >= 4) {
            Room* room = world.findRoomById(p[1]);
            if (room) room->addExit(p[2], p[3]);
        }
    }
    return world;
}