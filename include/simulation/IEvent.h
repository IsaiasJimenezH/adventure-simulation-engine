//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_IEVENT_H
#define PROYECTO02_IEVENT_H

#include"entities/Character.h"
#include"world/World.h"
#include"io/ILogger.h"
class IEvent {
public:
    virtual ~IEvent() = default;
    virtual std::string name() const = 0;
    virtual std::string type() const = 0;
    virtual std::string roomId() const = 0;

    virtual bool isCompleted() const = 0;

    virtual void execute(Character& character, World& world, ILogger& logger) = 0;

};


#endif //PROYECTO02_IEVENT_H