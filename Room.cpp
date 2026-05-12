//
// Created by ivanm on 12/05/2026.
//

#include "Room.h"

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