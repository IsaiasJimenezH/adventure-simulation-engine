//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_IENEMY_H
#define PROYECTO02_IENEMY_H


#include "entities/IEntity.h"

class Character;

class IEnemy : public IEntity {
public:
    virtual ~IEnemy() = default;

    virtual int attackPower() const = 0;
    virtual bool isDefeated() const = 0;
    virtual const std::string& roomId() const = 0;

    virtual void attack(Character& character) = 0;
    virtual void receiveDamage(int amount) = 0;
};


#endif //PROYECTO02_IENEMY_H