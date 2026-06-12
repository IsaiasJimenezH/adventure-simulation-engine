//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_WORLDLOADER_H
#define PROYECTO02_WORLDLOADER_H

#include "world/World.h"
#include <string>
#include"exceptions/FileException.h"
#include"exceptions/GameException.h"
class WorldLoader {
public:
    static World loadWorld(const std::string& path);
};
#endif
