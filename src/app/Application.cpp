#include "app/Application.h"
#include "io/WorldLoader.h"
#include <iostream>

int Application::run() {
    try {
        WorldLoader loader;
        World world = loader.loadWorld("../data/world.txt");

        std::cout << "World loaded successfully.\n";
        std::cout << "Start room: " << world.startRoom().name() << '\n';
        std::cout << "Description: " << world.startRoom().description() << '\n';
        std::cout << "\nAvailable exits:\n";

        for (const auto &exit: world.startRoom().exits()) {
            std::cout << "- " << exit.first << " -> " << exit.second << '\n';
        }
        return 0;
    } catch (const std::exception &exception) {
        std::cerr << "Application error: " << exception.what() << '\n';
        return 1;
    }
}
