//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_TRAPEVENT_H
#define PROYECTO02_TRAPEVENT_H

#include"IEvent.h"
class TrapEvent:public IEvent {
    private:
    int damage;
public:
    TrapEvent(const std::string& roomId, std::string name,ILogger& logger, int damage);
    [[nodiscard]] std::string type() const override ;
    void execute(Character &character) override;



};


#endif //PROYECTO02_TRAPEVENT_H