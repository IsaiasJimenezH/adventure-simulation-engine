//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_ENGINE_H
#define PROYECTO02_ENGINE_H
#include <sstream>
#include "world/World.h"
#include "entities/Character.h"
#include "io/ILogger.h"
#include "io/ReportWriter.h"
#include "entities/Item.h"
#include "entities/IEnemy.h"
#include "simulation/IEvent.h"
#include <memory>

class Engine {
private:
    World& world;
    Character& character;
    ILogger& logger;
    std::vector<Item> items_;
    std::vector<std::unique_ptr<IEnemy>> enemies_;
    std::vector<std::unique_ptr<IEvent>> events_;

    public:
    Engine(World& world, Character& character, ILogger& logger);
    void addEvent(std::unique_ptr<IEvent> event);
    void addItem(const Item& item);
    void addEnemy(std::unique_ptr<IEnemy> enemy);


    void processEnemiesInRoom(const std::string& roomId);
    void collectItemsInRoom(const std::string& roomId);
    void solveEventsPerRoom(const std::string& id) const;
    void run() ;
    void moveThroughRooms();
    bool allEventsAreSolved() const;
    bool roomHasPending(const std::string& id) const;
    [[nodiscard]] std::string findNextRoom(const std::string& currentId) const;
    [[nodiscard]] int amountSolvedEvents() const;
    [[nodiscard]] int amountUnSolvedEvents() const;

    int getAmountofEvents() const;
    [[nodiscard]] std::string getSolvedEvents() const;
    [[nodiscard]] std::string getUnSolvedEvents() const;

    [[nodiscard]] int amountDefeatedEnemies() const;
    [[nodiscard]] std::string getDefeatedEnemies() const;
};


#endif //PROYECTO02_ENGINE_H