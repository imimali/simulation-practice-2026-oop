//
// Created by imremali on 5/13/2026.
//

#ifndef SIMULATION_PRACTICE_2026_OOP_TESTS_H
#define SIMULATION_PRACTICE_2026_OOP_TESTS_H
#include "skirt.h"
#include "repo.h"
#include <assert.h>

#include "service.h"

void testDomain() {
    Skirt skirt{1,"gucci whatever","S",100,false};
    assert(skirt.getID()==1);
    assert(skirt.getPrice()==100);
    assert(skirt.getDescription()=="gucci whatever");
    assert(!skirt.isAvailable());
}

void testRepoGetAll() {
    Repository repo("testSkirts.txt");
    assert(repo.getAll().size()==2);
    Skirt skirt=repo.getAll().at(0);
    assert(skirt.getID()==1);
    Skirt skirt2=repo.getAll().at(1);
    assert(skirt2.getID()==2);
}

void testServiceGetAll() {
    Repository repo("testSkirts.txt");
    Service service{repo};
    assert(service.getAll().size()==2);
    Skirt skirt=service.getAll().at(0);
    assert(skirt.getID()==1);
    Skirt skirt2=service.getAll().at(1);
    assert(skirt2.getID()==2);
}

void testRepoFindById() {
    Repository repo("testSkirts.txt");
    auto fist = repo.getAll().at(0);
    assert(fist.getID()==repo.findById(1).getID());
}

void testServiceRentSkirt() {
    Repository repo("testSkirts.txt");
    Service service{repo};
    service.rentSkirt(1);
    auto skirt = repo.getAll().at(0);
    assert(!skirt.isAvailable());
    try {
        service.rentSkirt(2);
        assert(false);
    }catch (std::runtime_error& e) {
        assert(std::string(e.what())=="Trying to rent an unavailable skirt");
    }
}

void testServiceSort() {
    Repository repo("testSkirts.txt");
    Service service{repo};
    auto sortedByPrice = service.sortSkirtsByPrice();
    assert(sortedByPrice.at(0).getID()==2);
    assert(sortedByPrice.at(1).getID()==1);
    auto sortedBySize = service.sortSkirtsBySize();
    assert(sortedBySize.at(0).getID()==2);
    assert(sortedBySize.at(1).getID()==1);
}
void testAll() {
    testDomain();
    testRepoGetAll();
    testServiceGetAll();
    testRepoFindById();
    testServiceRentSkirt();
    testServiceSort();
}
#endif //SIMULATION_PRACTICE_2026_OOP_TESTS_H
