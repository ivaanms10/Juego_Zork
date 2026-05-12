//
// Created by ivanm on 12/05/2026.
//

#include "Player.h"
#include <iostream>

#include "Item.h"
#include "Room.h"

//Constructor por defecto
Player::Player() : Entity("Player Default","Personaje generado automaticamente"), currentRoom(nullptr) {

}

//Constructor parametrizado
Player::Player(const std::string &name, const std::string &description, Room *current_room, const std::list<Item *> &inventory) : Entity(name,description), currentRoom(current_room), inventory(inventory) {

}

/**
 * Metodo para mirar los datos de la habitacion, los objetos que hay y las salidas que tiene a otras habitaciones.
 */
void Player::Look() const {
    std::cout<<"The name of the room is: "<< currentRoom->name <<std::endl;
    std::cout<<"Description: "<< currentRoom->description <<std::endl;

    if (currentRoom->items.empty()) {
        std::cout<<"There are no items in this room"<<std::endl;
    }else {
        for (const auto &item : currentRoom->items) {
            std::cout<<"Item Name: " << item->name <<std::endl;
        }
    }

    if (currentRoom->exits.empty()) {
        std::cout<<"There are no exits in this room"<<std::endl;
    }else {
        for (const auto &exit : currentRoom->exits) {
            std::cout<<"Exit: " << exit.direction <<std::endl;
        }
    }

}

/**
 * Metodo para moverse entre habitaciones.
 * @param direction Direccion en la que se quiere mover el jugador dentro de la habitación.
 */
void Player::Go(const std::string &direction) {
    if (!direction.empty()) { //Check that the direction is correct and there are rooms available.
        Room* aux = currentRoom->GetExit(direction);
        if (aux == nullptr) {
            std::cout<<"There's no way out that way. " <<std::endl;
        }else {
            currentRoom = aux;
        }
    }
}

/**
 * Método para mostrar los objetos del inventario del jugador.
 */
void Player::Inventory() const {
    if (inventory.empty()) {
        std::cout<<"You dont have any item in your inventory."<<std::endl;
    }else {
        for (const auto &item : inventory) {
            std::cout<<"Item: " << item->name <<". "<< item->description<<std::endl;
        }
    }
}

/**
 * Método para guardar un item de la habitación en el inventario.
 * @param itemName Nombre del objeto que se quiere guardar en el inventario.
 */
void Player::Take(const std::string &itemName) {
    if (!itemName.empty() && !currentRoom->items.empty()) {
        auto iterator = currentRoom->items.begin();
        while (iterator != currentRoom->items.end()) {
            if (itemName == (*iterator)->name) {
                inventory.push_back(*iterator);
                currentRoom->items.erase(iterator);
                std::cout<<itemName<< " take successfully." <<std::endl;
                return;
            }
            ++iterator;
        }
        std::cout<<"The item '" << itemName << "' isn't in the room."<<std::endl;
    }
}

/**
 * Método para soltar un item del inventario en la habitación.
 * @param itemName Nombre del objeto que se quiere soltar en la habitación.
 */
void Player::Drop(const std::string &itemName) {
    if (!itemName.empty() && !inventory.empty()) {
        auto iterator = inventory.begin();
        while (iterator != inventory.end()) {
            if (itemName == (*iterator)->name) {
                currentRoom->items.push_back(*iterator);
                inventory.erase(iterator);
                std::cout<<itemName<< "drop to the room successfully." <<std::endl;
                return;
            }
            ++iterator;
        }
    }
}