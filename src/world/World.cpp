//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/world/World.h"

#include <stdexcept>

void World::addRoom(const Room& room) { rooms_[room.id()] = room; }
bool World::roomExists(const std::string& id) const { return rooms_.contains(id); }

Room* World::findRoomById(const std::string& id) {
    auto it = rooms_.find(id);
    return it == rooms_.end() ? nullptr : &it->second;
}

const Room* World::findRoomById(const std::string& id) const {
    auto it = rooms_.find(id);
    return it == rooms_.end() ? nullptr : &it->second;
}

void World::setStartRoom(const std::string& roomId) { startRoomId_ = roomId; }

Room& World::startRoom() { return rooms_.at(startRoomId_); }
const Room& World::startRoom() const { return rooms_.at(startRoomId_); }

const std::unordered_map<std::string, Room>& World::rooms() const { return rooms_; }