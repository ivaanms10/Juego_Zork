//
// Created by ivanm on 12/05/2026.
//

#ifndef PRACTICA_UPC_ENTITY_H
#define PRACTICA_UPC_ENTITY_H

#include <string>

class Entity {
public:
    std::string name;
    std::string description;

    Entity(const std::string& name, const std::string& description); //Constructor de la clase Item
    virtual ~Entity(); //Destructor de la clase Item
};

#endif