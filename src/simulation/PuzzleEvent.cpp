//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include <utility>

#include "../../include/simulation/PuzzleEvent.h"

PuzzleEvent::PuzzleEvent(const std::string &roomID, const std::string &nameE, ILogger &logger, std::string  requiredObjectId):IEvent(roomID,nameE,logger),requiredObjectId(std::move(requiredObjectId)) {
    completed_=false;
}

std::string PuzzleEvent::type() const {
    return "Puzzle Event";
}

void PuzzleEvent::execute(Character &character) {
    if (completed_) return;
logger_.log("-----Puzzle Event-----");
    if (character.hasItem(requiredObjectId)) {
        logger_.log("Character: "+character.name()+ " has solved: "+ nameE_ +" in room "+ roomId_ +  ", using item: #" + requiredObjectId
        );

        completed_ = true;
    } else {
        logger_.log("Character: "+character.name()+ " has failed to solve: "+ nameE_ +" in room "+ roomId_ +  ", Missing item: #" + requiredObjectId
       );

    }
}
