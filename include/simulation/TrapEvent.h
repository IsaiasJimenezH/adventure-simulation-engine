//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_TRAPEVENT_H
#define PROYECTO02_TRAPEVENT_H

#include"IEvent.h"
class TrapEvent:public IEvent {
    private:
    std::string roomID;
    std::string nameE;
    int damage;
    bool completed;
public:
    TrapEvent(std::string roomId, std::string name, int damage);
    [[nodiscard]] std::string name() const override;
    [[nodiscard]] std::string type() const override ;
    [[nodiscard]] std::string roomId() const override;
    [[nodiscard]] bool isCompleted()  const override ;
    void execute(Character &character,  ILogger &logger) override;



};


#endif //PROYECTO02_TRAPEVENT_H