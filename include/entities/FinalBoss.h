//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_FINALBOSS_H
#define PROYECTO02_FINALBOSS_H

#include "entities/IEnemy.h"

#include <string>

class FinalBoss final : public IEnemy {
private:
    std::string name_;
    int health_;
    int attackPower_;
    std::string roomId_;

public:
    FinalBoss(std::string name, int health, int attackPower, std::string roomId);

    std::string name() const override;
    std::string type() const override;
    bool isActive() const override;

    int attackPower() const override;
    bool isDefeated() const override;

    void attack(Character& character) override;
    void receiveDamage(int amount) override;

    const std::string& roomId() const override;

};

#endif //PROYECTO02_FINALBOSS_H