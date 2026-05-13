//
// Created by imremali on 5/13/2026.
//

#ifndef SIMULATION_PRACTICE_2026_OOP_SKIRT_H
#define SIMULATION_PRACTICE_2026_OOP_SKIRT_H
#include <string>
#include <utility>

class Skirt {
private:
    int id;
    std::string description;
    std::string size;
    int price;
    bool available;

public:
    Skirt(int id,
          std::string description,
          std::string size,
          int price,
          bool isAvailable)
    : id{id}, description(std::move(description)), size(std::move(size)), price(price), available(isAvailable) {
    }

    const int getID() const { return id; }
    const int getPrice() const { return price; }
    std::string getDescription()const { return description; }
    std::string getSize()const { return size; }
    bool isAvailable()const {return available;}
    void setAvailability(bool newAvailability) {
        available=newAvailability;
    }
};
#endif //SIMULATION_PRACTICE_2026_OOP_SKIRT_H
