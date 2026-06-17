//
// Created by Isaías Jiménez Herrera on 16/6/26.
//

#include "../../include/io/EventLoader.h"

#include "exceptions/FileException.h"
#include "exceptions/GameException.h"
#include "simulation/HealEvent.h"
#include "simulation/PuzzleEvent.h"
#include "simulation/TrapEvent.h"

#include <fstream>
#include <sstream>
#include <vector>

namespace {
    std::vector<std::string> split(const std::string& text, char delimiter = ';') {
        std::vector<std::string> parts;
        std::stringstream stream(text);
        std::string item;

        while (std::getline(stream, item, delimiter)) {
            parts.push_back(item);
        }

        return parts;
    }

    int parseInteger(const std::string& value, const std::string& context) {
        try {
            return std::stoi(value);
        }
        catch (...) {
            throw GameException("Invalid numeric value: " + value + ". " + context);
        }
    }
}

std::vector<std::unique_ptr<IEvent>> EventLoader::loadEvents(
    const std::string& path,
    ILogger& logger
) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw FileException("Cannot open events file: " + path);
    }

    std::vector<std::unique_ptr<IEvent>> events;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        if (line.empty()) {
            continue;
        }

        const auto parts = split(line);
        const std::string context = "Line " + std::to_string(lineNumber) + ": " + line;

        if (parts[0] == "HEAL") {
            if (parts.size() != 4) {
                throw GameException("Invalid HEAL event format. " + context);
            }

            events.push_back(std::make_unique<HealEvent>(
                parts[1],
                parts[2],
                logger,
                parseInteger(parts[3], context)
            ));
        }
        else if (parts[0] == "TRAP") {
            if (parts.size() != 4) {
                throw GameException("Invalid TRAP event format. " + context);
            }

            events.push_back(std::make_unique<TrapEvent>(
                parts[1],
                parts[2],
                logger,
                parseInteger(parts[3], context)
            ));
        }
        else if (parts[0] == "PUZZLE") {
            if (parts.size() != 4) {
                throw GameException("Invalid PUZZLE event format. " + context);
            }

            events.push_back(std::make_unique<PuzzleEvent>(
                parts[1],
                parts[2],
                logger,
                parts[3]
            ));
        }
        else {
            throw GameException("Unknown event type. " + context);
        }
    }

    if (events.empty()) {
        throw GameException("Events file does not contain any event: " + path);
    }

    return events;
}