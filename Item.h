//
// Created by ivanm on 12/05/2026.
//

#ifndef PRACTICA_UPC_ITEM_H
#define PRACTICA_UPC_ITEM_H

#include "Entity.h"

class Item : public Entity {
public:
    Item(const std::string& name, const std::string& description);
    ~Item();
};

#endif