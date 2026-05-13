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
};
#endif //SIMULATION_PRACTICE_2026_OOP_SERVICE_H
