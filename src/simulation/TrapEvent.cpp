//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include <utility>

#include "../../include/simulation/TrapEvent.h"

TrapEvent::TrapEvent(std::string roomId, std::string name, const int damage):roomID(std::move(roomId)),nameE(std::move(name)) ,damage(damage){
    completed=false;
}

std::string TrapEvent::name() const {
    return nameE;
}

std::string TrapEvent::type() const {
    return "Trap Event";
}

std::string TrapEvent::roomId() const {
    return roomID;
}

bool TrapEvent::isCompleted() const {
    return completed;
}

void TrapEvent::execute(Character &character,  ILogger &logger) {
    if (completed==true)return;
   character.receiveDamage(damage);
    logger.log("Character: "+character.name()+ "has completed: "+ nameE +
        "and has received  "
        + std::to_string(damage)+ "  damage points");

    completed=true;
}
