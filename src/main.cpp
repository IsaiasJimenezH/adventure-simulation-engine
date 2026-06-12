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
    // try {
    //     Character character("Isaac", 20,"1");
    //     const auto logger = std::make_unique<FileLogger>("../outputFiles/adventure_log.txt");
    //     World world = WorldLoader::loadWorld("../data/world.txt");
    //     ReportWriter report;
    //     Engine engine(world,character,*logger);
    //     // HealEvent healEvent("22","Heal Room",*logger,50);
    //     engine.addEvent(std::make_unique<HealEvent> ("entrance","Heal Room",*logger,50));
    //     engine.run();
    //
    //
    // }catch (GameException &e) {
    //     std::cerr<<e.what();
    // }catch (FileException &e) {
    //     std::cerr<<e.what();
    // }
    // catch (std::runtime_error &e) {
    //     std::cerr<<e.what();
    // }


     try {
        // --- Logger ---
        const auto logger = std::make_unique<FileLogger>("../outputFiles/adventure_log.txt");

        // --- World ---
        World world = WorldLoader::loadWorld("../data/world.txt");
        std::cout << "World loaded. Start room: " << world.startRoom().name() << "\n";

        // --- Character ---
        Character character("Isaac", 100, world.startRoom().id());
        std::cout << "Character: " << character.name()
                  << " | HP: " << character.health() << "\n\n";

        // --- Engine ---
        Engine engine(world, character, *logger);

        // --- Events ---
        // HealEvent en entrance — recupera HP
        engine.addEvent(std::make_unique<HealEvent>(
            "entrance", "Healing Fountain", *logger, 20
        ));

        // TrapEvent en forest_chamber — hace daño
        engine.addEvent(std::make_unique<TrapEvent>(
            "forest_chamber", "Spike Trap", *logger, 100
        ));

        // PuzzleEvent en forest_chamber — requiere un objeto
        engine.addEvent(std::make_unique<PuzzleEvent>(
            "forest_chamber", "Ancient Lock", *logger, "golden_key"
        ));

        // HealEvent en sanctuary — recupera HP al llegar
        engine.addEvent(std::make_unique<HealEvent>(
            "sanctuary", "Sacred Spring", *logger, 50
        ));

        // TrapEvent en sanctuary — trampa final
        engine.addEvent(std::make_unique<TrapEvent>(
            "sanctuary", "Laser Grid", *logger, 10
        ));
         character.addItem("golden_key");
        // --- Run ---
        std::cout << "=== Simulation Start ===\n\n";
        engine.run();
        std::cout << "\n=== Simulation End ===\n";

        // --- Final state ---
        std::cout << "\n--- Final State ---\n";
        std::cout << "Character: " << character.name() << "\n";
        std::cout << "HP: " << character.health() << "\n";
        std::cout << "Alive: " << (character.isAlive() ? "yes" : "no") << "\n";
        std::cout << "All events completed: " << (engine.allEventsAreSolved() ? "yes" : "no") << "\n";

        // --- Report ---
        ReportWriter::writeReport(character, engine);
        std::cout << "\nReport generated successfully.\n";

    } catch (const FileException& e) {
        std::cerr << "[FILE ERROR] " << e.what() << "\n";
        return 1;
    } catch (const GameException& e) {
        std::cerr << "[GAME ERROR] " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    return 0;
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
