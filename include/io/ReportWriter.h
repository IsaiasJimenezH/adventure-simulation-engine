//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_REPORTWRITER_H
#define PROYECTO02_REPORTWRITER_H

#include "entities/Character.h"
#include "exceptions/FileException.h"

#include <fstream>

class Engine;

class ReportWriter {
public:
    static void writeReport(const Character& character, const Engine& engine);

private:
    static void writeCharacterInfo(std::ofstream& file, const Character& character);
    static void writeVisitedRooms(std::ofstream& file, const Character& character);
    static void writeInventory(std::ofstream& file, const Character& character);
    static void writeCompletedEvents(std::ofstream& file, const Engine& engine);
    static void writeEnemySummary(std::ofstream& file, const Engine& engine);
    static void writeResult(std::ofstream& file, const Character& character, const Engine& engine);

};


#endif //PROYECTO02_REPORTWRITER_H