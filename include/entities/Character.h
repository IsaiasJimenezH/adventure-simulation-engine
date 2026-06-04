//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_CHARACTER_H
#define PROYECTO02_CHARACTER_H

#include "entities/IEntity.h"

#include <string>
#include <vector>

class Character final : public IEntity {
private:
    std::string name_;
    int health_;
    std::string currentRoomId_;
    std::vector<std::string> inventory_;

public:
    Character(std::string name, int health, std::string startRoomId);

    std::string name() const override;
    std::string type() const override;
    bool isActive() const override;

    int health() const;
    bool isAlive() const;

    void receiveDamage(int amount);
    void heal(int amount);

    void moveTo(const std::string &roomId);
    const std::string &currentRoomId() const;

    void addItem(const std::string &itemId);
    bool hasItem(const std::string &itemId) const;
    const std::vector<std::string> &inventory() const;


};


#endif //PROYECTO02_CHARACTER_H
