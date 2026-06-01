//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_IENTITY_H
#define PROYECTO02_IENTITY_H

#include <string>

class IEntity {
public:
    virtual ~IEntity() = default;

    virtual std::string name() const = 0;
    virtual std::string type() const = 0;
    virtual bool isActive() const = 0;
};

#endif //PROYECTO02_IENTITY_H