//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/simulation/Engine.h"

#include "exceptions/GameException.h"

Engine::Engine(World &world, Character &character, ILogger &logger):
world(world),
character(character),
logger(logger)
{
}

void Engine::addEvent(std::unique_ptr<IEvent> event) {
    if (event==nullptr) {
        throw GameException("Event cant be null.");
    }
    logger.log("Event <"+event->name()+"> registered."
        +" | type: "+ event->type()
        +" | room ID: "+ event->roomId()
    );
    events_.push_back(std::move(event));
}

void Engine::solveEventsPerRoom(const std::string& id) const {
    if (id.empty())
        throw GameException("Id can't be empty.");
    if (!world.roomExists(id))
        throw GameException("Room couldn't be found.");

    for (auto& event : events_) {
        if (event->roomId() == id && !event->isCompleted()) {
            logger.log("Executing event: " + event->name() + " in room: " + id);
            event->execute(character);
            if (event->isCompleted()) {
                logger.log("Event Completed: " + event->name());
            } else {
                logger.log("Event Failed: " + event->name());
            }
        }
    }
}

void Engine::run()  {

    logger.log("[ENGINE] Simulation started.");
    logger.log("[ENGINE] Start room: " + world.startRoom().id());

    moveThroughRooms();

    logger.log("[ENGINE] Simulation complete.");
    logger.log("[ENGINE] All events completed: " + std::string(allEventsAreSolved() ? "yes" : "no"));




}

void Engine::moveThroughRooms() {
    std::string currentId = world.startRoom().id();
    character.moveTo(currentId);  // primera room

    while (!allEventsAreSolved() && character.isAlive()) {
        const Room* room = world.findRoomById(currentId);
        if (!room) {
            logger.log("[ENGINE][WARN] Room not found: " + currentId);
            break;
        }

        logger.log("[MOVE] " + character.name() + " is in room: " + currentId);
        room->printRoom();
        solveEventsPerRoom(currentId);

        if (!character.isAlive()) {
            logger.log("[ENGINE] " + character.name() + " has died. Stopping.");
            std::cout << "[!] " << character.name() << " has died. Game over.\n";
            break;
        }

        std::string nextId = findNextRoom(currentId);
        if (nextId.empty()) {
            logger.log("[ENGINE] No more rooms to visit.");
            break;
        }

        currentId = nextId;
        character.moveTo(currentId);  // ✅ moveTo cada vez que cambia de room
    }
}






bool Engine::allEventsAreSolved() const {
    for (auto& event : events_) {
        if (!event->isCompleted())
            return false;

    }
    return true;
}

bool Engine::roomHasPending(const std::string& id) const {
    for (auto& event : events_) {
        if (event->roomId() == id && !event->isCompleted()) {
            return true;
        }
    }
    return false;
}

std::string Engine::findNextRoom(const std::string& currentId) const {
    const Room* room = world.findRoomById(currentId);
    if (!room || room->exits().empty()) return "";


    for (const auto& [direction, targetId] : room->exits()) {
        if (roomHasPending(targetId)) {
            logger.log("[ENGINE] Moving towards pending events: " + direction + " -> " + targetId);
            return targetId;
        }
    }



    const auto& firstExit = room->exits().begin();
    if (firstExit != room->exits().end()) {
        logger.log("[ENGINE] No pending events found, taking exit: "
                    + firstExit->first + " -> " + firstExit->second);
        return firstExit->second;
    }

    return "";
}

int Engine::amountSolvedEvents() const {
    int count = 0;
    for (auto& event : events_) {
        if (event->isCompleted())
            count++;
    }
    return count;
}

int Engine::amountUnSolvedEvents() const {
    int count = 0;
    for (auto& event : events_) {
        if (!event->isCompleted())
            count++;
    }
    return count;
}


int Engine::getAmountofEvents() const {
    int cont=0;
    for (auto& event : events_) {
        cont++;
    }
    return cont;
}

std::string Engine::getSolvedEvents() const {
    std::stringstream s;

    for (const auto& event : events_) {
        if (event->isCompleted()) {
            s<<"["<<event->type()<<"]"<<"    "<<event->name()<<"    "<<"{"<<event->roomId()<<"}"<<std::endl;
        }
    }
    return s.str();
}

std::string Engine::getUnSolvedEvents() const {
    std::stringstream s;
    for (auto& event : events_) {
        if (!event->isCompleted()) {
            s<<"["<<event->type()<<"]"<<"    "<<event->name()<<"    "<<"{"<<event->roomId()<<"}"<<std::endl;
        }
            return s.str();
    }
}


