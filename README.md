# 🗡️ Proyecto Zork — Práctica de Acceso UPC

## Descripción

Este proyecto es una aventura de texto (*Zork-like*) desarrollada en **C++** como parte de la preparación para la prueba de acceso a la UPC. El objetivo principal es demostrar el dominio de la **Programación Orientada a Objetos (POO)**, la **gestión de memoria dinámica** y el uso de la **STL** (*Standard Template Library*).

---

## Mapa del Mundo

El juego consta de **4 habitaciones** interconectadas formando un ciclo cerrado:

```
     (1) Terror ──────── (2) Fuego
          │                   │
         Down                Down
          │                   │
     (3) Agua  ───────  (4) Aire
```

| # | Habitación | Salidas disponibles         |
|---|------------|-----------------------------|
| 1 | Terror     | `Right` → Fuego, `Down` → Agua |
| 2 | Fuego      | `Left` → Terror, `Down` → Aire  |
| 3 | Agua       | `Up` → Terror, `Right` → Aire   |
| 4 | Aire       | `Up` → Fuego, `Left` → Agua     |

---

## Comandos del Juego

El sistema procesa los comandos introducidos por consola a través de la clase `World`:

| Comando              | Descripción                                                                 |
|----------------------|-----------------------------------------------------------------------------|
| `look`               | Muestra el nombre y descripción de la habitación actual, junto con los objetos y salidas disponibles. |
| `go [dirección]`     | Mueve al personaje entre las habitaciones (ej: `go Right`, `go Up`).         |
| `inventory`          | Lista los objetos que el jugador lleva consigo.                              |
| `take [objeto]`      | Recoge un objeto de la habitación y lo guarda en el inventario.              |
| `drop [objeto]`      | Suelta un objeto del inventario en la estancia actual.                       |

---

## Estructura de Clases

El código se organiza siguiendo una jerarquía basada en una **clase base abstracta**:

```
Entity  (abstracta)
├── Room
├── Item
└── Player
```

| Clase    | Responsabilidad                                                                                                        |
|----------|------------------------------------------------------------------------------------------------------------------------|
| `Entity` | Clase base abstracta. Contiene los atributos comunes: nombre y descripción.                                           |
| `Room`   | Gestiona las salidas (`map<string, Room*>`) y los objetos presentes en cada localización.                             |
| `Item`   | Representa los objetos interactuables del mundo.                                                                       |
| `Player` | Controla la lógica del usuario: su posición actual (`Room*`) y su inventario (`vector<Item*>`).                       |
| `World`  | Motor principal: instancia el mapa, procesa la entrada del usuario y garantiza la correcta liberación de memoria.     |

---

## Gestión de Memoria

Para evitar **fugas de memoria** (*memory leaks*), la clase `World` mantiene un vector centralizado:

```cpp
vector<Entity*> entities;
```

Todos los objetos creados con `new` se registran en este vector. El **destructor de `World`** se encarga de liberar recursivamente toda la memoria dinámica al cerrar el programa:

```cpp
World::~World() {
    for (Entity* e : entities) {
        delete e;
    }
    entities.clear();
}
```

---

## Ejemplo de Uso

```
> look
Estás en Terror. Una habitación sombría y angustiante.
Salidas: Right (Fuego), Down (Agua)
Objetos: antorcha

> take antorcha
Has recogido: antorcha

> inventory
Llevas: antorcha

> go Right
Te diriges hacia Fuego...

> look
Estás en Fuego. El calor es insoportable.
Salidas: Left (Terror), Down (Aire)
Objetos: ninguno
```

---

## Compilación y Ejecución

```bash
g++ -std=c++17 -Wall -o zork main.cpp
./zork
```

---

## Autor

Proyecto desarrollado como práctica para la **Prueba de Acceso a la UPC** por Iván Morales Sánchez (ivaanms10).
