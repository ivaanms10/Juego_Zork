//
// Created by ivanm on 12/05/2026.
//

#include "Room.h"

#include <iostream>

#include "Item.h"

//Constructor por defecto
Room::Room() : Entity("Habitacion1", "Habitacion creada por defecto") {

}

//Constructor parametrizado
Room::Room(const std::string &name, const std::string &description) : Entity(name, description) {

}

//Constructor parametrizado
Room::Room(const std::string &name, const std::string &description, const std::list<Exit > &exits, const std::list<Item *> &items) : Entity(name, description), exits(exits), items(items) {

}

/**
 * Metodo para obtener la habitacion de la direccion que ha indicado el player.
 * @param direction Direccion a la que se quiere mover el jugador.
 * @return Puntero a la habitacion en la direccion indicada por el jugador.
 */
Room* Room::GetExit(const std::string &direction) const {
    if (!direction.empty()) {
        for (const auto &exit : this->exits) {
            if (direction == exit.direction) {
                return exit.destination;
            }
        }
    }
    return nullptr;
}

/**
 * Método para comprobar si la puerta esta bloqueada o no.
 * @param direction Dirección de la salida en la que quiere ir el jugador.
 * @return True si la puerta esta bloqueada, False si no lo esta
 */
bool Room::isBlock(const std::string &direction) {
    if (!direction.empty()) {
        for (const auto &exit : this->exits) {
            if (direction == exit.direction) {
                return exit.block;
            }
        }
    }
    return false;
}

/**
 * Método para abrir la puerta si esta bloqueada.
 * @param direction Direccion de la salida en la que quiere ir el jugador.
 * @param inventario Lista con los objetos que tiene el jugador.
 */
bool Room::OpenDoor(const std::string &direction, const std::list<Item*> &inventario) {
    if (!direction.empty()) {
        for (auto &exit : this->exits) {
            if (direction == exit.direction) {
                for (const auto &item : inventario) {
                    if (exit.key == item->name) {
                        exit.block = false;
                        std::cout<<"You open the door correctly."<<std::endl;
                        return true;
                    }
                }
                std::cout<<"You need " << exit.key <<" to open the door."<<std::endl;
                break;
            }
        }
    }
    return false;
}