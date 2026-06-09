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
#include"world/World.h"
#include"io/ReportWriter.h"
#include"simulation/Engine.h"
#include"io/WorldLoader.h"
#include<memory>

#include "entities/Item.h"
#include "exceptions/GameException.h"

int main() {

    // try {
    try {
        Character character("Isaac", 20,"1");
        const auto logger = std::make_unique<FileLogger>("../outputFiles/adventure_log.txt");
        World world = WorldLoader::loadWorld("../data/world.txt");
        ReportWriter report;
        Engine engine(world,character,*logger);
        // HealEvent healEvent("22","Heal Room",*logger,50);
        engine.addEvent(std::make_unique<HealEvent> ("entrance","Heal Room",*logger,50));
        engine.run();


    }catch (GameException &e) {
        std::cerr<<e.what();
    }catch (FileException &e) {
        std::cerr<<e.what();
    }
    catch (std::runtime_error &e) {
        std::cerr<<e.what();
    }

    //     Item item1("1","Key","Usable","25");
    //     character.addItem("1");





    //     HealEvent healEvent("22","Heal Room",*logger,50);
    //     HealEvent healEvent2("23","Heal Room 2",*logger,20);
    //     TrapEvent trapEvent("24","Spiky Trap",*logger,20);
    //     PuzzleEvent puzzleEvent("25","Door",*logger,"2");
    //     PuzzleEvent puzzleEvent2("26","Door 2",*logger,"1");
    //     healEvent.execute(character);
    //     healEvent2.execute(character);
    //     puzzleEvent.execute(character);
    //     puzzleEvent2.execute(character);
    //     trapEvent.execute(character);
    //     trapEvent.execute(character);
    //     std::cout<<character.health()<<std::endl;
    //     std::cout<<character.health();
    //
    // }catch (FileException& e) {
    //     std::cerr << e.what() << std::endl;
    // }
    //
    // Application app;
    // return app.run();


    return 0;
}
