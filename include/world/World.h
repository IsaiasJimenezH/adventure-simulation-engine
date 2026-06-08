//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_WORLD_H
#define PROYECTO02_WORLD_H

#include "world/Room.h"
#include <unordered_map>
#include <string>

class World {
private:
    std::unordered_map<std::string, Room> rooms_;
    std::string startRoomId_;
public:
    void addRoom(const Room& room);
    bool roomExists(const std::string& id) const;

    Room* findRoomById(const std::string& id);
    const Room* findRoomById(const std::string& id) const;

    void setStartRoom(const std::string& roomId);

    Room& startRoom();
    const Room& startRoom() const;

    const std::unordered_map<std::string, Room>& rooms() const;
};

#endif //PROYECTO02_WORLD_H