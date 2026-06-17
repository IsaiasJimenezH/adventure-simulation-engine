//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "io/ReportWriter.h"

#include "simulation/Engine.h"

void ReportWriter::writeReport(const Character& character, const Engine& engine) {
    std::ofstream file("../outputFiles/final_report.txt");

    if (!file.is_open()) {
        throw FileException("Final report file could not be opened.");
    }

    file << "========================================\n";
    file << "        FINAL ADVENTURE REPORT          \n";
    file << "========================================\n\n";

    writeCharacterInfo(file, character);
    writeVisitedRooms(file, character);
    writeInventory(file, character);
    writeCompletedEvents(file, engine);
    writeEnemySummary(file, engine);
    writeResult(file, character, engine);
}

void ReportWriter::writeCharacterInfo(std::ofstream& file, const Character& character) {
    file << "---------------------------------------------\n";
    file << "            CHARACTER REPORT                 \n";
    file << "---------------------------------------------\n";
    file << "Character name: " << character.name() << '\n';
    file << "Final HP: " << character.health() << '\n';

    if (character.isAlive()) {
        file << character.name() << " ended the simulation alive.\n";
    } else {
        file << character.name() << " died during the simulation.\n";
    }

    file << '\n';
}

void ReportWriter::writeVisitedRooms(std::ofstream& file, const Character& character) {
    file << "---------------------------------------------\n";
    file << "            VISITED ROOMS                    \n";
    file << "---------------------------------------------\n";
    file << "Number of visited rooms: " << character.getVisitedRooms().size() << '\n';
    file << character.infoVisitedRooms();
    file << "Last room visited: " << character.getLastRoomId() << "\n\n";
}

void ReportWriter::writeInventory(std::ofstream& file, const Character& character) {
    file << "---------------------------------------------\n";
    file << "            INVENTORY REPORT                 \n";
    file << "---------------------------------------------\n";

    if (character.inventory().empty()) {
        file << "Inventory is empty.\n";
    } else {
        file << "Collected items:\n";
        for (const auto& itemId : character.inventory()) {
            file << " - " << itemId << '\n';
        }
    }

    file << '\n';
}

void ReportWriter::writeCompletedEvents(std::ofstream& file, const Engine& engine) {
    const std::string pendingEvents = engine.getUnSolvedEvents();

    file << "---------------------------------------------\n";
    file << "            EVENTS SUMMARY                   \n";
    file << "---------------------------------------------\n";
    file << "Total events: " << engine.getAmountofEvents() << '\n';
    file << "Amount of solved events: " << engine.amountSolvedEvents() << '\n';
    file << "Amount of unsolved events: " << engine.amountUnSolvedEvents() << "\n\n";

    file << "Completed:\n";
    file << engine.getSolvedEvents();

    file << "\nPending:\n";
    if (pendingEvents.empty()) {
        file << "NONE\n";
    } else {
        file << pendingEvents;
    }

    file << '\n';
}

void ReportWriter::writeEnemySummary(std::ofstream& file, const Engine& engine) {
    const std::string defeatedEnemies = engine.getDefeatedEnemies();

    file << "---------------------------------------------\n";
    file << "            ENEMY SUMMARY                    \n";
    file << "---------------------------------------------\n";
    file << "Defeated enemies: " << engine.amountDefeatedEnemies() << '\n';

    if (defeatedEnemies.empty()) {
        file << "NONE\n";
    } else {
        file << defeatedEnemies;
    }

    file << '\n';
}

void ReportWriter::writeResult(std::ofstream& file, const Character& character, const Engine& engine) {
    file << "---------------------------------------------\n";
    file << "            RESULT                           \n";
    file << "---------------------------------------------\n";
    file << "Simulation completed: " << (engine.allEventsAreSolved() ? "YES" : "NO") << '\n';
    file << "Character survived: " << (character.isAlive() ? "YES" : "NO") << '\n';
    file << "Final result: " << ((engine.allEventsAreSolved() && character.isAlive()) ? "SUCCESS" : "FAILED") << '\n';
}
