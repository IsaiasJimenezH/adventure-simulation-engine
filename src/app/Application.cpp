#include "app/Application.h"

#include "entities/CaveBat.h"
#include "entities/Guardian.h"
#include "entities/FinalBoss.h"
#include "exceptions/FileException.h"
#include "exceptions/GameException.h"
#include "io/FileLogger.h"
#include "io/CharacterLoader.h"
#include "io/ItemLoader.h"
#include "io/EventLoader.h"
#include "io/ReportWriter.h"
#include "io/WorldLoader.h"
#include "simulation/Engine.h"

#include <exception>
#include <iostream>
#include <memory>

int Application::run() {
    try {
        const auto logger = std::make_unique<FileLogger>("../outputFiles/adventure_log.txt");

        World world = WorldLoader::loadWorld("../data/world.txt");

        Character character = CharacterLoader::loadCharacter("../data/character.txt");

        Engine engine(world, character, *logger);

        for (const auto& item : ItemLoader::loadItems("../data/items.txt")) {
            engine.addItem(item);
        }

        engine.addEnemy(std::make_unique<CaveBat>(
            "Cave Bat", 20, 5, "forest_chamber"
        ));

        engine.addEnemy(std::make_unique<Guardian>(
            "Temple Guardian", 30, 10, "sanctuary"
        ));

        engine.addEnemy(std::make_unique<FinalBoss>(
            "Dark Warlord", 40, 20, "sanctuary"
        ));

        for (auto& event : EventLoader::loadEvents("../data/events.txt", *logger)) {
            engine.addEvent(std::move(event));
        }

        std::cout << "=== Simulation Start ===\n\n";

        engine.run();

        std::cout << "\n=== Simulation End ===\n";

        std::cout << "\n--- Final State ---\n";
        std::cout << "Character: " << character.name() << '\n';
        std::cout << "HP: " << character.health() << '\n';
        std::cout << "Alive: " << (character.isAlive() ? "yes" : "no") << '\n';
        std::cout << "All events completed: "
                  << (engine.allEventsAreSolved() ? "yes" : "no") << '\n';

        ReportWriter::writeReport(character, engine);

        std::cout << "\nReport generated successfully.\n";

        return 0;
    }
    catch (const FileException& exception) {
        std::cerr << "[FILE ERROR] " << exception.what() << '\n';
        return 1;
    }
    catch (const GameException& exception) {
        std::cerr << "[GAME ERROR] " << exception.what() << '\n';
        return 1;
    }
    catch (const std::exception& exception) {
        std::cerr << "[ERROR] " << exception.what() << '\n';
        return 1;
    }
}