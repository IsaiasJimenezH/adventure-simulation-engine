//
// Created by Isaías Jiménez Herrera on 16/6/26.
//

#ifndef PROYECTO02_EVENTLOADER_H
#define PROYECTO02_EVENTLOADER_H

#include "io/ILogger.h"
#include "simulation/IEvent.h"

#include <memory>
#include <string>
#include <vector>

class EventLoader {
public:
    static std::vector<std::unique_ptr<IEvent>> loadEvents(
        const std::string& path,
        ILogger& logger
    );
};

#endif // PROYECTO02_EVENTLOADER_H