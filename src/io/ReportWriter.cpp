//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#include "../../include/io/ReportWriter.h"

void ReportWriter::writeReport(const Character &character, const Engine &engine) {
    std::string p;
    std::ofstream file("../outputFiles/final_report.txt");
    if (!file.is_open()) {
        throw FileException("File couldnt be opened.");
    }
    file << "========================================\n";
    file << "        FINAL ADVENTURE REPORT          \n";
    file << "========================================\n\n";
    file<<"---------------------------------------------"<<std::endl;
    file<<"            CHARACTER REPORT            "<<std::endl;
    file<<"---------------------------------------------"<<std::endl;
    file<<"Character name: "<<character.name()<<std::endl;
    file<<"Final HP: "<<character.health()<<std::endl;
    if (character.isAlive()==true)
        file<<character.name()<<" has ended the simulation alive."<<std::endl;
    else
        file<<character.name()<<" died during the simulation ."<<std::endl;

    file<<"---------------------------------------------"<<std::endl;
    file<<"            VISITED ROOMS            "<<std::endl;
    file<<"---------------------------------------------"<<std::endl;
    file<<"Number of visited Rooms: "<<character.getVisitedRooms().size()<<std::endl;
    file<<character.infoVisitedRooms()<<std::endl;
    file<<"Last room visited: "<<character.getLastRoomId()<<std::endl;

    file<<"---------------------------------------------"<<std::endl;
    file<<"            EVENTS SUMMARY           "<<std::endl;
    file<<"---------------------------------------------"<<std::endl;
    file<<"Total events: "<<engine.getAmountofEvents()<<std::endl;
    file<<"Amount of solved events: "<<engine.amountSolvedEvents()<<std::endl;
    file<<"Amount of unsolved events: "<<engine.amountUnSolvedEvents()<<std::endl;

    file<<"Completed: "<<std::endl;
    file<<engine.getSolvedEvents()<<std::endl;
    p=engine.getUnSolvedEvents();
    file<<"Pending: "<<std::endl;
    if (p.empty())
        file<<"NONE"<<std::endl;
    else
    file<<p<<std::endl;

    file<<"---------------------------------------------"<<std::endl;
    file<<"            RESULT            "<<std::endl;
    file<<"---------------------------------------------"<<std::endl;

    if (engine.allEventsAreSolved())
        file<<"Simulation completed: "<<"YES"<<std::endl;
    else
    file<<"Simulation completed: "<<"NO"<<std::endl;
    if (character.isAlive())
        file<<"Character Survived: "<<"YES"<<std::endl;
    else
    file<<"Character Survived: "<<"NO"<<std::endl;


    // std::vector<std::string> tools=character.inventory();
    // file<<"Characters inventory: "<<std::endl;
    // for (const auto& tool : tools) {
    //     file<<" - "<<tool<<std::endl;
    // }


    //arreglar visited rooms crear vector y eliminar la primera posicion

}
