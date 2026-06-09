//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_REPORTWRITER_H
#define PROYECTO02_REPORTWRITER_H

#include"entities/Character.h"
#include"world/World.h"
#include"simulation/Engine.h"
#include"exceptions/FileException.h"
#include<fstream>
class Engine;
class ReportWriter {
public:
    explicit ReportWriter()=default;
    static void writeReport(const Character& character,const Engine& engine);

    void writeCharacterInfo(std::ofstream& file, const Character& character);
    void writeInventory(std::ofstream& file, const Character& character);
    void writeCompletedEvents(std::ofstream& file, const Engine& engine);
    void writeResult(std::ofstream& file, const Engine& engine);
    
};


#endif //PROYECTO02_REPORTWRITER_H