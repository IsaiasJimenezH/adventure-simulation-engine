//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/entities/Item.h"

#include <stdexcept>
#include <utility>

Item::Item(std::string id, std::string name, std::string type, std::string roomId)
    : id_(std::move(id)),
      name_(std::move(name)),
      type_(std::move(type)),
      roomId_(std::move(roomId)),
      collected_(false) {
    if (id_.empty()) {
        throw std::invalid_argument("Item id cannot be empty.");
    }

    if (name_.empty()) {
        throw std::invalid_argument("Item name cannot be empty.");
    }

    if (type_.empty()) {
        throw std::invalid_argument("Item type cannot be empty.");
    }

    if (roomId_.empty()) {
        throw std::invalid_argument("Item room id cannot be empty.");
    }
}

std::string Item::name() const {
    return name_;
}

std::string Item::type() const {
    return type_;
}

bool Item::isActive() const {
    return !collected_;
}

const std::string& Item::id() const {
    return id_;
}

const std::string& Item::roomId() const {
    return roomId_;
}

bool Item::isCollected() const {
    return collected_;
}

void Item::collect() {
    collected_ = true;
}