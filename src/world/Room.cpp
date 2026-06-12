//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/world/Room.h"

#include <iostream>
#include <ostream>
#include<stdexcept>
Room::Room(std::string id, std::string name, std::string description)
    : id_(std::move(id)),
      name_(std::move(name)),
      description_(std::move(description)) {

    if (id_.empty()) {
        throw std::invalid_argument("Room id cannot be empty.");
    }
    if (name_.empty()) {
        throw std::invalid_argument("Room name cannot be empty.");
    }
    if (description_.empty()) {
        throw std::invalid_argument("Room description cannot be empty.");
    }
}

const std::string& Room::id() const { return id_; }
const std::string& Room::name() const { return name_; }
const std::string& Room::description() const { return description_; }

void Room::addExit(const std::string& direction, const std::string& targetRoomId) {
    if (direction.empty()) {
        throw std::invalid_argument("Exit direction cannot be empty.");
    }
    if (targetRoomId.empty()) {
        throw std::invalid_argument("Target room id cannot be empty.");
    }
    exits_[direction] = targetRoomId;

}

bool Room::hasExit(const std::string& direction) const {
    return exits_.contains(direction);              
}

std::string Room::getExit(const std::string& direction) const {
    const auto it = exits_.find(direction);
    if (it == exits_.end()) {
        return "";
    }
    return it->second;
}

const std::map<std::string, std::string>& Room::exits() const {
    return exits_;
}

void Room::printRoom() const {
    std::cout<<"----Room Info----"<<std::endl;
    std::cout<<"Id: "<<id_<<std::endl;
    std::cout<<"Name: "<<name_<<std::endl;
    std::cout<<"Description: "<<description_<<std::endl;


}
