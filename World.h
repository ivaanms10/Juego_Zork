//
// Created by ivanm on 12/05/2026.
//

#ifndef PRACTICA_UPC_WORLD_H
#define PRACTICA_UPC_WORLD_H

#include <vector>
#include <string>

class Entity;
class Player;

class World {
public:
    std::vector<Entity*> entities;
    Player* player = nullptr;

    World(); //Constructor por defecto
    ~World(); //Destructor

    bool ProcessCommand(const std::vector<std::string>& args);
    void CreateWorld();
};

#endif
