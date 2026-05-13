//
// Created by imremali on 5/13/2026.
//

#ifndef SIMULATION_PRACTICE_2026_OOP_SERVICE_H
#define SIMULATION_PRACTICE_2026_OOP_SERVICE_H
#include "repo.h"
class Service {
private:
    Repository& repo;
public:
    Service(Repository& repo):repo{repo} {

    }
    std::vector<Skirt> getAll() {
        return repo.getAll();
    }

    void rentSkirt(int id) {
        Skirt& skirt = repo.findById(id);
        if (!skirt.isAvailable()) {
            throw std::runtime_error("Trying to rent an unavailable skirt");
        }
        skirt.setAvailability(false);
    }
};
#endif //SIMULATION_PRACTICE_2026_OOP_SERVICE_H
