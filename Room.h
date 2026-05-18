//
// Created by ivanm on 12/05/2026.
//

#ifndef PRACTICA_UPC_ROOM_H
#define PRACTICA_UPC_ROOM_H

#include "Entity.h"
#include <list>

class Item;

struct Exit {
    std::string direction;
    class Room* destination;
    bool block;
    std::string key;
};

class Room : public Entity {
public:
    std::list<Exit> exits;
    std::list<Item*> items;

    Room(); //Constructor por defecto
    Room(const std::string &name, const std::string &description); //Constructor parametrizado
    Room(const std::string &name, const std::string &description, const std::list<Exit> &exits, const std::list<Item *> &items); //Constructor parametrizado
    ~Room() override  = default; //Destructor de la clase Room

    // TODO: Implementar para buscar si hay una salida en esa dirección
    Room* GetExit(const std::string& direction) const;
    bool isBlock(const std::string& direction);
    bool OpenDoor(const std::string &direction, const std::list<Item*> &inventario);

    // Metodos setter de la clase Room.
    void set_exits(const std::list<Exit> &exits) { this->exits = exits; }
    void set_items(const std::list<Item*> &items) { this->items = items;}

};

#endif