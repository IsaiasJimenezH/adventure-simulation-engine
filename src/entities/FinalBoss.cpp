//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/entities/FinalBoss.h"
#include "../../include/entities/Character.h"

#include <stdexcept>
#include <utility>

FinalBoss::FinalBoss(std::string name, int health, int attackPower, std::string roomId)
    : name_(std::move(name)),
      health_(health),
      attackPower_(attackPower),
      roomId_(std::move(roomId)) {
    if (name_.empty()) {
        throw std::invalid_argument("FinalBoss name cannot be empty.");
    }

    if (health_ <= 0) {
        throw std::invalid_argument("FinalBoss health must be greater than zero.");
    }

    if (attackPower_ < 0) {
        throw std::invalid_argument("FinalBoss attack power cannot be negative.");
    }

    if (roomId_.empty()) {
        throw std::invalid_argument("FinalBoss room id cannot be empty.");
    }
}

std::string FinalBoss::name() const {
    return name_;
}

std::string FinalBoss::type() const {
    return "FinalBoss";
}

bool FinalBoss::isActive() const {
    return !isDefeated();
}

int FinalBoss::attackPower() const {
    return attackPower_;
}

bool FinalBoss::isDefeated() const {
    return health_ <= 0;
}

void FinalBoss::attack(Character& character) {
    if (!isDefeated()) {
        character.receiveDamage(attackPower_);
    }
}

void FinalBoss::receiveDamage(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Damage amount cannot be negative.");
    }

    health_ -= amount;

    if (health_ < 0) {
        health_ = 0;
    }
}

const std::string& FinalBoss::roomId() const {
    return roomId_;
}