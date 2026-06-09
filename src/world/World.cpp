//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/world/World.h"

#include <stdexcept>

void World::addRoom(const Room& room) {
    if (room.id().empty()) {
        throw std::invalid_argument("Room id cannot be empty.");
}
    if (roomExists(room.id())) {
        throw std::runtime_error("Duplicated room id: " + room.id());
    }
    rooms_.emplace(room.id(), room);
}

bool World::roomExists(const std::string& id) const { return rooms_.contains(id); }

Room* World::findRoomById(const std::string& id) {
    const auto it = rooms_.find(id);
    if (it == rooms_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Room* World::findRoomById(const std::string& id) const {
    const auto it = rooms_.find(id);
    if (it == rooms_.end()) {
        return nullptr;
    }
    return &it->second;
}

void World::setStartRoom(const std::string& roomId) {
    if (roomId.empty()) {
        throw std::invalid_argument("Start room id cannot be empty.");
    }

    if (!roomExists(roomId)) {
        throw std::runtime_error("Start room does not exist: " + roomId);
    }
    startRoomId_ = roomId;
}

Room& World::startRoom() {
    if (startRoomId_.empty()) {
        throw std::runtime_error("Start room has not been defined.");
    }
    return rooms_.at(startRoomId_);
}

const Room& World::startRoom() const { if (startRoomId_.empty()) {
    throw std::runtime_error("Start room has not been defined.");
}
    return rooms_.at(startRoomId_);
}

const std::unordered_map<std::string, Room>& World::rooms() const { return rooms_; }