//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_ITEM_H
#define PROYECTO02_ITEM_H

#include "entities/IEntity.h"

#include <string>

class Item final : public IEntity {
    private:
    std::string id_;
    std::string name_;
    std::string type_;
    std::string roomId_;
    bool collected_;

public:
    Item(std::string id, std::string name, std::string type, std::string roomId);

    std::string name() const override;
    std::string type() const override;
    bool isActive() const override;

    const std::string& id() const;
    const std::string& roomId() const;

    bool isCollected() const;
    void collect();

};


#endif //PROYECTO02_ITEM_H