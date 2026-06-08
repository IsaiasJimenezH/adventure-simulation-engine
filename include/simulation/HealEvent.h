//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_HEALEVENT_H
#define PROYECTO02_HEALEVENT_H

#include"IEvent.h"
class HealEvent:public IEvent {
private:
    int healPoints;
    public:
    HealEvent(const std::string &roomIds, const std::string &name, ILogger& logger ,int healPoints);
     [[nodiscard]] std::string type() const override ;
    void execute(Character &character) override;
};


#endif //PROYECTO02_HEALEVENT_H