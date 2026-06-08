//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_IEVENT_H
#define PROYECTO02_IEVENT_H

#include <utility>

#include"entities/Character.h"
#include"world/World.h"
#include"io/ILogger.h"
class IEvent {
protected:
    std::string roomId_;
    std::string nameE_;
    bool completed_;
    ILogger& logger_;
public:
    explicit IEvent( std::string roomId, std::string nameE, ILogger& logger_):roomId_(std::move(roomId)),
    nameE_(std::move(nameE)),logger_(logger_) {
        completed_=false;
    }
    virtual ~IEvent() = default;
    [[nodiscard]] virtual std::string name() const {
        return nameE_;
    }
    [[nodiscard]] virtual std::string type() const = 0;
    [[nodiscard]] virtual std::string roomId() const {
        return roomId_;
    }

    [[nodiscard]] virtual bool isCompleted() const {
        return completed_;
    }

    virtual void execute(Character& character) = 0;

};


#endif //PROYECTO02_IEVENT_H