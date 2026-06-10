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
    // try {
    //     logger.log("=====SIMULATION STARTED=====");
    //     const Room startRoom=world.startRoom();
    //
    //     character.setStartRoomId(startRoom.id());
    //
    //     logger.log("Starting Room ID: " + startRoom.id());
    //     startRoom.printRoom();
    //     solveEventsPerRoom(startRoom.id());
    //
    // }catch (GameException &e) {
    //     throw GameException(e);
    // }
    logger.log("[ENGINE] Simulation started.");
    logger.log("[ENGINE] Start room: " + world.startRoom().id());

    moveThroughRooms();

    logger.log("[ENGINE] Simulation complete.");
    logger.log("[ENGINE] All events completed: " + std::string(allEventsAreSolved() ? "yes" : "no"));


}

void Engine::moveThroughRooms() {
    // Start at the start room
    std::string currentId = world.startRoom().id();
    character.moveTo(currentId);

    // Keep moving until all events are solved or character dies
    while (!allEventsAreSolved() && character.isAlive()) {
        const Room* room = world.findRoomById(currentId);
        if (!room) {
            logger.log("[ENGINE][WARN] Room not found: " + currentId);
            break;
        }

        logger.log("[MOVE] " + character.name() + " is in room: " + currentId);
        room->printRoom();

        // Solve pending events in this room first
        solveEventsPerRoom(currentId);

        if (!character.isAlive()) {
            logger.log("[ENGINE] " + character.name() + " has died. Stopping.");
            std::cout << "[!] " << character.name() << " has died. Game over.\n";
            break;
        }

        // Find next room to move to — first exit that still has pending events
        // or any exit if none have pending events here
        std::string nextId = findNextRoom(currentId);

        if (nextId.empty()) {
            logger.log("[ENGINE] No more rooms to visit.");
            break;
        }

        currentId = nextId;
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

    // First pass — look for an exit leading to a room with pending events
    for (const auto& [direction, targetId] : room->exits()) {
        if (roomHasPending(targetId)) {
            logger.log("[ENGINE] Moving towards pending events: " + direction + " -> " + targetId);
            return targetId;
        }
    }

    // Second pass — if no pending events anywhere, take the first exit
    // (allows revisiting rooms freely)
    const auto& firstExit = room->exits().begin();
    if (firstExit != room->exits().end()) {
        logger.log("[ENGINE] No pending events found, taking exit: "
                    + firstExit->first + " -> " + firstExit->second);
        return firstExit->second;
    }

    return "";
}
