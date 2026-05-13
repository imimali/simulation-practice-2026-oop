//
// Created by imremali on 5/13/2026.
//

#ifndef SIMULATION_PRACTICE_2026_OOP_SERVICE_H
#define SIMULATION_PRACTICE_2026_OOP_SERVICE_H
#include "repo.h"
#include <map>

class Service {
private:
    Repository &repo;

public:
    Service(Repository &repo) : repo{repo} {
    }

    std::vector<Skirt> getAll() {
        return repo.getAll();
    }

    void rentSkirt(int id) {
        Skirt &skirt = repo.findById(id);
        if (!skirt.isAvailable()) {
            throw std::runtime_error("Trying to rent an unavailable skirt");
        }
        skirt.setAvailability(false);
    }

    std::vector<Skirt> sortSkirtsBySize() {
        std::vector<Skirt> result{repo.getAll()};
        std::map<std::string, int> sizeMap;
        sizeMap["xs"] = 0;
        sizeMap["s"] = 1;
        sizeMap["m"] = 2;
        sizeMap["l"] = 3;
        sizeMap["xl"] = 4;
        sizeMap["xxl"] = 5;
        std::sort(result.begin(), result.end(),
                  [&sizeMap](const Skirt &skirt1, const Skirt &skirt2) {
                      return sizeMap[skirt1.getSize()] < sizeMap[skirt2.getSize()];
                  });
        return result;
    }

    std::vector<Skirt> sortSkirtsByPrice() {
        std::vector<Skirt> result{repo.getAll()};

        std::sort(result.begin(), result.end(),
                  [](const Skirt &skirt1, const Skirt &skirt2) {
                      return skirt1.getPrice() < skirt2.getPrice();
                  });
        return result;
    }
};
#endif //SIMULATION_PRACTICE_2026_OOP_SERVICE_H
