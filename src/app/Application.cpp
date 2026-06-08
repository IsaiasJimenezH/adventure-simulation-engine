#include "app/Application.h"
#include "io/WorldLoader.h"
#include <iostream>

int Application::run() {
    WorldLoader loader;
    auto world = loader.loadWorld("data/world.txt");

    std::cout << "World loaded successfully\n";
    std::cout << "Start room: " << world.startRoom().name() << '\n';
    return 0;
}