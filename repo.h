//
// Created by imremali on 5/13/2026.
//

#ifndef SIMULATION_PRACTICE_2026_OOP_REPO_H
#define SIMULATION_PRACTICE_2026_OOP_REPO_H
#include "skirt.h"
#include <vector>
#include <fstream>
#include <sstream>
#include<algorithm>
class Repository {
private:
    std::vector<Skirt> elements;
    std::string fileName;
    void readFromFile() {
        std::ifstream file(fileName);
        if (!file.is_open()) {
            throw std::runtime_error("File could not be opened");
        }
        while (!file.eof()) {
            std::string line;
            std::getline(file, line);
            if (line.empty()) {
                continue;
            }
            std::stringstream sStream(line);
            std::string id, price, description, size, available;

            std::getline(sStream,id,',');
            std::getline(sStream,description,',');
            std::getline(sStream,size,',');
            std::getline(sStream,price,',');
            std::getline(sStream,available,',');

            Skirt skirt (std::stoi(id),
                description,
                size,
                std::stoi(price),
                std::stoi(available));
            this->elements.push_back(skirt);
        }
    }
public:
    Repository(const std::string& fileName):fileName(fileName) {
        readFromFile();
    }

    std::vector<Skirt> getAll(){return elements;}

    Skirt& findById(int id) {
        auto result = std::find_if(elements.begin(),elements.end(),[id](const Skirt&current) {
            return current.getID()==id;
        });
        if (result==elements.end()) {
            throw std::runtime_error("Element not found for id: "+std::to_string(id));
        }
        return *result;
    }


};

#endif //SIMULATION_PRACTICE_2026_OOP_REPO_H
