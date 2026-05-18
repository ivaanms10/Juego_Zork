//
// Created by ivanm on 12/05/2026.
//

#include "World.h"
#include "Room.h"
#include "Player.h"
#include "Item.h"
#include <list>
#include <iostream>

//Constructor por defecto
World::World() {
    CreateWorld();
}

//Destructor
World::~World() {
    for (Entity *e : entities ) {
        delete e;
    }
    entities.clear();
}

/**
 * Método que crea un mundo con habitaciones, onjetos y un jugador
 */
void World::CreateWorld() {
    // 1. Crear habitaciones (new Room)
    Room* room1 = new Room("Terror","Habitacion del terror");
    Room* room2 = new Room("Fuego","Habitacion del fuego");
    Room* room3 = new Room("Agua","Habitacion del agua");
    Room* room4 = new Room("Aire","Habitacion del Aire");

    // 2. Crear conexiones (new Exit)
    std::list<Exit> exit1 = {{"Right", room2,true,"Llave3"},{"Down", room3, false}};
    std::list<Exit> exit2 = {{"Left",room1,true,"Llave Perdida"}, {"Down",room4,true,"Llave2"}};
    std::list<Exit> exit3 = {{"Right",room4,true,"Llave1"}, {"Up",room1,false}};
    std::list<Exit> exit4 = {{"Left",room3,true,"Llave1"}, {"Up",room2,true,"Llave2"}};

    // 3. Crear items (new Item) y meterlos en habitaciones
    Item *item1 = new Item("Mascara","Se pone en la cabeza");
    Item *item2 = new Item("Motosierra","Sirve para asustar");
    Item *llave_agua_aire = new Item("Llave1","Sirve para abrir la puerta desde la habitacion del agua al aire o viceversa");
    std::list<Item*> items_room1; items_room1.push_back(item1); items_room1.push_back(item2); items_room1.push_back(llave_agua_aire);

    Item *item3 = new Item("Ascuas","Cenizas muy calientes");
    Item *llave_terror_fuego = new Item("Llave3", "Sirve para abrir la puerta desde la habitacion del terror al fuego.");
    std::list<Item*> items_room2; items_room2.push_back(item3); items_room2.push_back(llave_terror_fuego);

    Item *llave_aire_fuego = new Item("Llave2","Sirve para abrir la puerta desde la habitacion del aire al fuego o viceversa");
    std::list<Item*> items_room3; items_room3.push_back(llave_aire_fuego);

    Item *item4 = new Item("Ventilador","Sirve para mover el aire");
    Item *item5 = new Item("Abanico","Es manual");
    std::list<Item*> items_room4; items_room4.push_back(item4); items_room4.push_back(item5);

    // 4. Asignamos a las habitaciones las salidas y los objetos.
    room1->set_exits(exit1); room2->set_exits(exit2); room3->set_exits(exit3); room4->set_exits(exit4);
    room1->set_items(items_room1);  room2->set_items(items_room2);  room3->set_items(items_room3); room4->set_items(items_room4);

    // 5. Crear al jugador (new Player)
    std::list<Item*> inventario;
    player = new Player("Ivan","Morales Sanchez",room3,inventario);

    // 6. Meter TODO en el vector 'entities' para su limpieza posterior
    entities.push_back(player); entities.push_back(room1); entities.push_back(room2); entities.push_back(room3); entities.push_back(room4);
    entities.push_back(item1); entities.push_back(item2); entities.push_back(item3); entities.push_back(item4); entities.push_back(item5);
    entities.push_back(llave_agua_aire); entities.push_back(llave_aire_fuego); entities.push_back(llave_terror_fuego);
}

/**
 * Método que procesa los comandos introducidos por el jugador.
 * @param args Comando que ha usado el jugador.
 * @return True si hay un comando, False si no ha introducido ningun comando.
 */
bool World::ProcessCommand(const std::vector<std::string>& args){
    if (args.empty()){ return false; }
    std::string command = args[0];

    // TODO: Añadir "take", "drop", "inventory"...
    if (command == "look") {
        player->Look();
    }else if (command == "go") {
         if (args.size() > 1) player->Go(args[1]);
         else std::cout << "Where do you want to go?\n";
    }else if (command == "inventory") {
        player->Inventory();
    }else if (command == "take") {
        if (args.size() > 1) player->Take(args[1]);
        else std::cout << "What item do you want to take?\n";
    }else if (command == "drop") {
        if (args.size() > 1) player->Drop(args[1]);
        else std::cout << "What item do you want to drop?\n";
    }

    return true;
}