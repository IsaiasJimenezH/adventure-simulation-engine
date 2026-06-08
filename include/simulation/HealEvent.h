//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_HEALEVENT_H
#define PROYECTO02_HEALEVENT_H

#include"IEvent.h"
class HealEvent:public IEvent {
private:
    std::string roomIds;
    int healPoints;
    bool completed;
    std::string nameE;
    public:
    HealEvent( std::string name, std::string roomId, int healPoints);
    [[nodiscard]] std::string name() const override;
     [[nodiscard]] std::string type() const override ;
     [[nodiscard]] std::string roomId() const override;
     [[nodiscard]] bool isCompleted()  const override ;
    void execute(Character &character, World &world, ILogger &logger) override;
};


#endif //PROYECTO02_HEALEVENT_H