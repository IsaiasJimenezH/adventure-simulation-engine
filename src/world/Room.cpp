//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/world/Room.h"


Room::Room(std::string id, std::string name, std::string description)
    :id_(std::move(id)), name_(std::move(name)), description_(std::move(description)) {
}

const std::string& Room::id() const { return id_; }
const std::string& Room::name() const { return name_; }
const std::string& Room::description() const { return description_; }

void Room::addExit(const std::string& direction, const std::string& targetRoomId) {
    exits_[direction] = targetRoomId;
}

bool Room::hasExit(const std::string& direction) const {
    return exits_.contains(direction);              
}

std::string Room::getExit(const std::string& direction) const {
    auto it = exits_.find(direction);
    return it == exits_.end() ? "" : it->second;
}

const std::map<std::string, std::string>& Room::exits() const {
    return exits_;
}
