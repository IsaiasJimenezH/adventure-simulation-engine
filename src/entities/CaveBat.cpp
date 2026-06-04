//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/entities/CaveBat.h"
#include "../../include/entities/Character.h"

#include <stdexcept>
#include <utility>

CaveBat::CaveBat(std::string name, int health, int attackPower, std::string roomId)
    : name_(std::move(name)),
      health_(health),
      attackPower_(attackPower),
      roomId_(std::move(roomId)) {
    if (name_.empty()) {
        throw std::invalid_argument("CaveBat name cannot be empty.");
    }

    if (health_ <= 0) {
        throw std::invalid_argument("CaveBat health must be greater than zero.");
    }

    if (attackPower_ < 0) {
        throw std::invalid_argument("CaveBat attack power cannot be negative.");
    }

    if (roomId_.empty()) {
        throw std::invalid_argument("CaveBat room id cannot be empty.");
    }
}

std::string CaveBat::name() const {
    return name_;
}

std::string CaveBat::type() const {
    return "CaveBat";
}

bool CaveBat::isActive() const {
    return !isDefeated();
}

int CaveBat::attackPower() const {
    return attackPower_;
}

bool CaveBat::isDefeated() const {
    return health_ <= 0;
}

void CaveBat::attack(Character& character) {
    if (!isDefeated()) {
        character.receiveDamage(attackPower_);
    }
}

void CaveBat::receiveDamage(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Damage amount cannot be negative.");
    }

    health_ -= amount;

    if (health_ < 0) {
        health_ = 0;
    }
}

const std::string& CaveBat::roomId() const {
    return roomId_;
}