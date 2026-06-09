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

void Engine::solveEventsPerRoom(const std::string& id) {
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
// void Engine::solveEventsPerRoom(const std::string& id)  {
//
//     if (id.empty())
//         throw GameException("Id can't be empty.");
//     if (world.roomExists(id)==false)
//         throw GameException("Room couldnt be found .");
//     for (auto &event: events_) {
//         if (event->roomId()==id && event->isCompleted()==false) {
//             logger.log("Executing event: " + event->name()+ " in room: "+ id
//             );
//             event->execute(character);
//             if (event->isCompleted()==true) {
//                 logger.log("Event Completed: " + event->name());
//             }else {
//                 logger.log("Event Failed: " + event->name());
//             }
//
//         }
//     }
//
// }

void Engine::run()  {
    try {
        logger.log("=====SIMULATION STARTED=====");
        const Room startRoom=world.startRoom();

        character.setStartRoomId(startRoom.id());

        logger.log("Starting Room ID: " + startRoom.id());
        startRoom.printRoom();
        solveEventsPerRoom(startRoom.id());

    }catch (GameException &e) {
        throw GameException(e);
    }


}
