//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include <utility>

#include "../../include/simulation/TrapEvent.h"

TrapEvent::TrapEvent(const std::string& roomId, std::string name,ILogger& logger, int damage):IEvent(roomId,std::move(name),logger),damage(damage) {
    completed_=false;

}

std::string TrapEvent::type() const {
    return "Trap Event";
}



void TrapEvent::execute(Character &character) {
    if (completed_==true)return;
   character.receiveDamage(damage);
    logger_.log("-----Trap Event Completed-----");
    logger_.log("Character: "+character.name()+ " has completed: "+ nameE_ +" in room "+ roomId_ +
        " and has received  "
        + std::to_string(damage)+ "  damage points.");

    completed_=true;
}
