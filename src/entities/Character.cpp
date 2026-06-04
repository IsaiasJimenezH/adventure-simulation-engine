//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/entities/Character.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

Character::Character(std::string name, int health, std::string startRoomId)
    : name_(std::move(name)),
      health_(health),
      currentRoomId_(std::move(startRoomId)) {
    if (name_.empty()) {
        throw std::invalid_argument("Character name cannot be empty.");
    }

    if (health_ <= 0) {
        throw std::invalid_argument("Character health must be greater than zero.");
    }

    if (currentRoomId_.empty()) {
        throw std::invalid_argument("Start room id cannot be empty.");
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
        throw std::invalid_argument("Damage amount cannot be negative.");
    }

    health_ -= amount;

    if (health_ < 0) {
        health_ = 0;
    }
}

void Character::heal(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Heal amount cannot be negative.");
    }

    health_ += amount;

    if (health_ > 100) {
        health_ = 100;
    }
}

void Character::moveTo(const std::string& roomId) {
    if (roomId.empty()) {
        throw std::invalid_argument("Room id cannot be empty.");
    }

    currentRoomId_ = roomId;
}

const std::string& Character::currentRoomId() const {
    return currentRoomId_;
}

void Character::addItem(const std::string& itemId) {
    if (itemId.empty()) {
        throw std::invalid_argument("Item id cannot be empty.");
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