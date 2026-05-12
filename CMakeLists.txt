cmake_minimum_required(VERSION 4.2)
project(Practica_UPC)

set(CMAKE_CXX_STANDARD 20)

add_executable(Practica_UPC main.cpp Entity.h Room.h Item.h Player.h World.h World.cpp
        Player.cpp
        Room.cpp
        Entity.cpp
        Item.cpp)