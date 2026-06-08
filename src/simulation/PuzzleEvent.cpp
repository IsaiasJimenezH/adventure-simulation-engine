//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include <utility>

#include "../../include/simulation/PuzzleEvent.h"

PuzzleEvent::PuzzleEvent(const std::string &roomID, const std::string &nameE, std::string  requiredObjectId, ILogger &logger):IEvent(roomID,nameE,logger),requiredObjectId(std::move(requiredObjectId)) {
    completed_=false;
}

std::string PuzzleEvent::type() const {
    return "Puzzle Event";
}

void PuzzleEvent::execute(Character &character) {
    if (completed_) return;

    if (character.hasItem(requiredObjectId)) {
        logger_.log("Puzzle solved in room: " + roomId_ +
                    ". Used item: " + requiredObjectId);
        completed_ = true;
    } else {
        logger_.log("Puzzle failed in room: " + roomId_ +
                    ". Missing item: " + requiredObjectId);
    }
}
