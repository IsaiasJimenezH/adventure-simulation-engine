//
// Created by Isaías Jiménez Herrera on 16/6/26.
//

#ifndef PROYECTO02_ITEMLOADER_H
#define PROYECTO02_ITEMLOADER_H

#include "entities/Item.h"

#include <string>
#include <vector>

class ItemLoader {
public:
    static std::vector<Item> loadItems(const std::string& path);
};

#endif // PROYECTO02_ITEMLOADER_H