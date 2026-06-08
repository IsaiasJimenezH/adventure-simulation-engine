//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_PUZZLEEVENT_H
#define PROYECTO02_PUZZLEEVENT_H

#include"IEvent.h"
class PuzzleEvent :public IEvent{
private:
    std::string requiredObjectId;
    public:
    PuzzleEvent(const std::string &roomID, const std::string &nameE,ILogger& logger, std::string  requiredObjectId);

    [[nodiscard]] std::string type() const override ;

    void execute(Character &character) override;
};



#endif //PROYECTO02_PUZZLEEVENT_H