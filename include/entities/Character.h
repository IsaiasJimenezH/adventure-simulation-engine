//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_CHARACTER_H
#define PROYECTO02_CHARACTER_H

#include "entities/IEntity.h"

#include <string>
#include <vector>
#include <sstream>
class Character final : public IEntity {
private:
    std::string name_;
    int health_;
    std::string currentRoomId_;
    std::vector<std::string> inventory_;
    std::vector<std::string> visitedRooms_;

public:
    Character(std::string name, int health, std::string startRoomId);

    [[nodiscard]] std::string name() const override;
    [[nodiscard]] std::string type() const override;
    [[nodiscard]] bool isActive() const override;

    [[nodiscard]] int health() const;
    [[nodiscard]] bool isAlive() const;

    void receiveDamage(int amount);
    void heal(int amount);

    void moveTo(const std::string &roomId);
    [[nodiscard]] const std::string &currentRoomId() const;

    void addItem(const std::string &itemId);
    [[nodiscard]] bool hasItem(const std::string &itemId) const;
    [[nodiscard]] const std::vector<std::string> &inventory() const;

    [[nodiscard]] std::vector<std::string> getVisitedRooms() const;
    void setStartRoomId(const std::string &startRoomId);
    [[nodiscard]] std::string getLastRoomId() const;
    [[nodiscard]] std::string getStartRoomId() const;
    std::string infoVisitedRooms() const;


};


#endif //PROYECTO02_CHARACTER_H
