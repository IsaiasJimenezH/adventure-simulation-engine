//
// Created by Isaías Jiménez Herrera on 25/5/26.
//

#ifndef PROYECTO02_ROOM_H
#define PROYECTO02_ROOM_H

#include <string>
#include <map>

class Room {
private:
    std::string id_;
    std::string name_;
    std::string description_;
    std::map<std::string, std::string> exits_;
public:
    Room() = default;
    Room(std::string id, std::string name, std::string description);

    const std::string& id() const;
    const std::string& name() const;
    const std::string& description() const;

    void addExit(const std::string& direction, const std::string& targetRoomId);
    bool hasExit(const std::string& direction) const;
    std::string getExit(const std::string& direction) const;

    const std::map<std::string, std::string>& exits() const;

    void printRoom() const;
};



#endif //PROYECTO02_ROOM_H