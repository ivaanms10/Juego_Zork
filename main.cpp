#include "World.h"
#include <iostream>
#include <sstream>
#include <vector>

int main() {
    World myWorld;
    std::string input;

    std::cout << "Bienvenido a la prueba de Zork.\n";

    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, input);

        std::stringstream ss(input);
        std::string word;
        std::vector<std::string> args;
        while (ss >> word) args.push_back(word);

        if (!args.empty()) {
            if (args[0] == "quit") break;
            myWorld.ProcessCommand(args);
        }
    }

    return 0;
}