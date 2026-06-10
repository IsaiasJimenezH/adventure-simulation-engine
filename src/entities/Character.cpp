//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/entities/Character.h"
#include"exceptions/GameException.h"
#include <algorithm>
#include <iostream>

#include <utility>

Character::Character(std::string name, const int health, std::string startRoomId)
    : name_(std::move(name)),
      health_(health),
      currentRoomId_(std::move(startRoomId)) {
    visitedRooms_.push_back(std::move(startRoomId));
    if (name_.empty()) {
        throw GameException("Character name cannot be empty.");
    }

    if (health_ <= 0) {
        throw GameException("Character health must be greater than zero.");
    }

    if (currentRoomId_.empty()) {
        throw GameException("Start room id cannot be empty.");
    }
}

std::string Character::name() const {
    return name_;
}

std::string Character::type() const {
    return "Character";
}

bool Character::isActive() const {
    return isAlive();
}

int Character::health() const {
    return health_;
}

bool Character::isAlive() const {
    return health_ > 0;
}

void Character::receiveDamage(int amount) {
    if (amount < 0) {
        throw  GameException("Damage amount cannot be negative.");
    }

    health_ -= amount;

    if (health_ < 0) {
        health_ = 0;
    }
}

void Character::heal(int amount) {
    if (amount < 0) {
        throw  GameException("Heal amount cannot be negative.");
    }

    health_ += amount;

    if (health_ > 100) {
        health_ = 100;
    }
}

void Character::moveTo(const std::string& roomId) {
    if (roomId.empty()) {
        throw  GameException("Room id cannot be empty.");
    }

    currentRoomId_ = roomId;
    if (std::find(visitedRooms_.begin(), visitedRooms_.end(), roomId) == visitedRooms_.end()) {
        visitedRooms_.push_back(roomId);
    }

}

const std::string& Character::currentRoomId() const {
    return currentRoomId_;
}

void Character::addItem(const std::string& itemId) {
    if (itemId.empty()) {
        throw  GameException("Item id cannot be empty.");
    }

    if (!hasItem(itemId)) {
        inventory_.push_back(itemId);
    }
}

bool Character::hasItem(const std::string& itemId) const {
    return std::find(inventory_.begin(), inventory_.end(), itemId) != inventory_.end();
}

const std::vector<std::string>& Character::inventory() const {
    return inventory_;
}

std::vector<std::string> Character::getVisitedRooms() const {
    return visitedRooms_;
}

void Character::setStartRoomId(const std::string &startRoomId) {
    currentRoomId_ = startRoomId;
}

std::string Character::getLastRoomId() const {
    return visitedRooms_[visitedRooms_.size()-1];
}

std::string Character::getStartRoomId() const {
    return visitedRooms_.front();
}

std::string Character::infoVisitedRooms() const {\
    std::stringstream s;
    for (const auto& roomIt : visitedRooms_) {
        s<< " - "<<roomIt<<std::endl;;
    }
    return s.str();
}
