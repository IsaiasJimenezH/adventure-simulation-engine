//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_TRAPEVENT_H
#define PROYECTO02_TRAPEVENT_H

#include"IEvent.h"
class TrapEvent:public IEvent {
    private:
    std::string roomID;
    std::string name;
    int damage;
    bool completed;
public:
    TrapEvent(std::string roomId, std::string name, int damage);



};


#endif //PROYECTO02_TRAPEVENT_H