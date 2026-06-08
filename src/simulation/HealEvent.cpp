//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include <utility>

#include "../../include/simulation/HealEvent.h"

HealEvent::HealEvent(std::string name,std::string roomId, int healPoints):
roomIds(std::move(roomId)), healPoints(healPoints),nameE(std::move(name)) {
    completed=false;
}

std::string HealEvent::name() const {
    return nameE;
}

std::string HealEvent::type() const {
    return "Heal Event";
}

std::string HealEvent::roomId() const {
    return roomIds;
}

bool HealEvent::isCompleted() const {
    return completed;
}

void HealEvent::execute(Character &character, World &world, ILogger &logger) {
    if (completed==true)return;
    character.heal(healPoints);
    logger.log("Character: "+character.name()+ "has completed: "+ nameE +
        "and has been rewarded with "
        + std::to_string(healPoints)+ " points");
    
    completed=true;

}


