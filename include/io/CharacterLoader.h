//
// Created by Isaías Jiménez Herrera on 16/6/26.
//

#ifndef PROYECTO02_CHARACTERLOADER_H
#define PROYECTO02_CHARACTERLOADER_H

#include "entities/Character.h"

#include <string>

class CharacterLoader {
public:
    static Character loadCharacter(const std::string& path);
};

#endif // PROYECTO02_CHARACTERLOADER_H