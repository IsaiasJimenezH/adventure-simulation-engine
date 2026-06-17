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

void Engine::addItem(const Item& item) {
    logger.log("Item <" + item.name() + "> registered."
        + " | type: " + item.type()
        + " | room ID: " + item.roomId()
    );

    items_.push_back(item);
}

void Engine::addEnemy(std::unique_ptr<IEnemy> enemy) {
    if (enemy == nullptr) {
        throw GameException("Enemy cannot be null.");
    }

    logger.log("Enemy <" + enemy->name() + "> registered."
        + " | type: " + enemy->type()
        + " | room ID: " + enemy->roomId()
        + " | attack power: " + std::to_string(enemy->attackPower())
    );

    enemies_.push_back(std::move(enemy));
}

void Engine::processEnemiesInRoom(const std::string& roomId) {
    if (roomId.empty()) {
        throw GameException("Room id cannot be empty when processing enemies.");
    }

    for (const auto& enemy : enemies_) {
        if (enemy->roomId() == roomId && enemy->isActive()) {
            logger.log("[ENEMY] " + enemy->name()
                + " attacks " + character.name()
                + " | damage: " + std::to_string(enemy->attackPower())
            );

            enemy->attack(character);

            logger.log("[ENEMY] " + character.name()
                + " HP after attack: " + std::to_string(character.health())
            );

            enemy->receiveDamage(999);

            logger.log("[ENEMY] " + enemy->name() + " was defeated.");
        }
    }
}

void Engine::collectItemsInRoom(const std::string& roomId) {
    if (roomId.empty()) {
        throw GameException("Room id cannot be empty when collecting items.");
    }

    for (auto& item : items_) {
        if (item.roomId() == roomId && !item.isCollected()) {
            character.addItem(item.id());
            item.collect();

            logger.log("[ITEM] " + character.name()
                + " collected item: " + item.name()
                + " | id: " + item.id()
                + " | type: " + item.type()
                + " | room ID: " + roomId
            );
        }
    }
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
        collectItemsInRoom(currentId);
        processEnemiesInRoom(currentId);

        if (!character.isAlive()) {
            logger.log("[ENGINE] " + character.name() + " has died after an enemy attack. Stopping simulation.");
            std::cout << "[!] " << character.name() << " has died. Game over.\n";
            break;
        }

        solveEventsPerRoom(currentId);

        if (allEventsAreSolved()) {
            logger.log("[ENGINE] All events completed. Stopping simulation.");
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

    }
    return s.str();
}

int Engine::amountDefeatedEnemies() const {
    int count = 0;

    for (const auto& enemy : enemies_) {
        if (enemy->isDefeated()) {
            count++;
        }
    }

    return count;
}

std::string Engine::getDefeatedEnemies() const {
    std::stringstream stream;

    for (const auto& enemy : enemies_) {
        if (enemy->isDefeated()) {
            stream << " - " << enemy->name()
                   << " [" << enemy->type() << "]"
                   << " in room " << enemy->roomId()
                   << '\n';
        }
    }

    return stream.str();
}
