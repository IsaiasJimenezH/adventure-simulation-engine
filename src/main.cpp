//
// Created by Isaías Jiménez Herrera on 24/5/26.
//
#include"io/FileLogger.h"
#include<iostream>
#include"entities/Character.h"
#include"simulation/HealEvent.h"
#include<memory>
int main() {

    try {
        Character character("Isaac", 20,"1");
        const auto logger = std::make_unique<FileLogger>("../outputFiles/logFile.txt");
        HealEvent healEvent("22","Heal Room",*logger,50);
        healEvent.execute(character);
        std::cout<<character.health();

    }catch (FileException& e) {
        std::cerr << e.what() << std::endl;
    }


    return 0;
}