cmake_minimum_required(VERSION 3.20)
project(Proyecto02)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB_RECURSE SOURCES
        "src/*.cpp"
)

add_executable(Proyecto02 ${SOURCES}
        src/main.cpp
        include/entities/IEntity.h
        src/entities/Character.cpp
        include/entities/Character.h
        src/entities/Item.cpp
        include/entities/Item.h
        include/entities/IEnemy.h
        src/entities/Guardian.cpp
        include/entities/Guardian.h
        src/entities/CaveBat.cpp
        include/entities/CaveBat.h
        src/entities/FinalBoss.cpp
        include/entities/FinalBoss.h
        src/world/Room.cpp
        include/world/Room.h
        src/world/World.cpp
        include/world/World.h
        src/simulation/Engine.cpp
        include/simulation/Engine.h
        include/simulation/IEvent.h
        src/simulation/TrapEvent.cpp
        include/simulation/TrapEvent.h
        src/simulation/HealEvent.cpp
        include/simulation/HealEvent.h
        src/simulation/PuzzleEvent.cpp
        include/simulation/PuzzleEvent.h
        include/io/ILogger.h
        src/io/WorldLoader.cpp
        include/io/WorldLoader.h
        src/io/ReportWriter.cpp
        include/io/ReportWriter.h
        src/exceptions/GameException.cpp
        include/exceptions/GameException.h
        src/io/FileLogger.cpp
        include/io/FileLogger.h
        src/exceptions/FileException.cpp
        include/exceptions/FileException.h "include/app/Application.h" "src/app/Application.cpp"
        src/io/CharacterLoader.cpp
        include/io/CharacterLoader.h
        src/io/ItemLoader.cpp
        include/io/ItemLoader.h
        src/io/EventLoader.cpp
        include/io/EventLoader.h)