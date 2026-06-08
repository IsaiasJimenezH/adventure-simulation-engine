//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include <utility>

#include "../../include/simulation/HealEvent.h"

HealEvent::HealEvent(const std::string &roomIds,const std::string &name,ILogger& logger,
    const int healPoints):IEvent(roomIds,name,logger),healPoints(healPoints)
 {

}

std::string HealEvent::type() const {
    return "Heal Event";
}

void HealEvent::execute(Character &character) {
    if (completed_==true)return;
    character.heal(healPoints);
    logger_.log("-----Heal Event Completed-----");
    logger_.log("Character: "+ character.name()+ " has completed " + name() +" in room "+ roomId_ +
        " and has been rewarded with "
        + std::to_string(healPoints)+ " health points.");
    
    completed_=true;
}


