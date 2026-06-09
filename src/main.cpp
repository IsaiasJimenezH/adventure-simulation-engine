//
// Created by Isaías Jiménez Herrera on 24/5/26.
//
#include"io/FileLogger.h"
#include<iostream>
#include"entities/Character.h"
#include"simulation/HealEvent.h"
#include"simulation/TrapEvent.h"
#include"simulation/PuzzleEvent.h"
#include"app/Application.h"
#include<memory>

#include "entities/Item.h"

int main() {

    try {
        Character character("Isaac", 20,"1");
        Item item1("1","Key","Usable","25");
        character.addItem("1");
        const auto logger = std::make_unique<FileLogger>("../outputFiles/adventure_log.txt");
        HealEvent healEvent("22","Heal Room",*logger,50);
        HealEvent healEvent2("23","Heal Room 2",*logger,20);
        TrapEvent trapEvent("24","Spiky Trap",*logger,20);
        PuzzleEvent puzzleEvent("25","Door",*logger,"2");
        PuzzleEvent puzzleEvent2("26","Door 2",*logger,"1");
        healEvent.execute(character);
        healEvent2.execute(character);
        puzzleEvent.execute(character);
        puzzleEvent2.execute(character);
        trapEvent.execute(character);
        trapEvent.execute(character);
        std::cout<<character.health()<<std::endl;
        std::cout<<character.health();

    }catch (FileException& e) {
        std::cerr << e.what() << std::endl;
    }

    Application app;
    return app.run();


    return 0;
}
