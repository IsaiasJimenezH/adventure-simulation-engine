//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/entities/Guardian.h"
#include "../include/entities/Character.h"

#include <stdexcept>
#include <utility>

Guardian::Guardian(std::string name, int health, int attackPower, std::string roomId)
    : name_(std::move(name)),
      health_(health),
      attackPower_(attackPower),
      roomId_(std::move(roomId)) {
    if (name_.empty()) {
        throw std::invalid_argument("Guardian name cannot be empty.");
    }

    if (health_ <= 0) {
        throw std::invalid_argument("Guardian health must be greater than zero.");
    }

    if (attackPower_ < 0) {
        throw std::invalid_argument("Guardian attack power cannot be negative.");
    }

    if (roomId_.empty()) {
        throw std::invalid_argument("Guardian room id cannot be empty.");
    }
}

std::string Guardian::name() const {
    return name_;
}

std::string Guardian::type() const {
    return "Guardian";
}

bool Guardian::isActive() const {
    return !isDefeated();
}

int Guardian::attackPower() const {
    return attackPower_;
}

bool Guardian::isDefeated() const {
    return health_ <= 0;
}

void Guardian::attack(Character& character) {
    if (!isDefeated()) {
        character.receiveDamage(attackPower_);
    }
}

void Guardian::receiveDamage(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Damage amount cannot be negative.");
    }

    health_ -= amount;

    if (health_ < 0) {
        health_ = 0;
    }
}

const std::string& Guardian::roomId() const {
    return roomId_;
}