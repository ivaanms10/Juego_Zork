//
// Created by ivanm on 12/05/2026.
//

#ifndef PRACTICA_UPC_PLAYER_H
#define PRACTICA_UPC_PLAYER_H

#include "Entity.h"
#include <list>

class Room;
class Item;

class Player : public Entity {
public:
    Room* currentRoom;
    std::list<Item*> inventory;


    Player();//Constructor por defecto
    Player(const std::string &name, const std::string &description, Room *current_room, const std::list<Item *> &inventory);//Constructor parametrizado
    ~Player() override = default;//Destructor de la clase player

    // TODO: Lógica de comandos del jugador
    void Look() const;
    void Go(const std::string& direction);
    void Take(const std::string& itemName);
    void Drop(const std::string& itemName);
    void Inventory() const;

    // Metodos setter de la clase player.
    void set_current_room(Room *current_room) { currentRoom = current_room; }
    void set_inventory(const std::list<Item *> &inventory) { this->inventory = inventory; }
};

#endif