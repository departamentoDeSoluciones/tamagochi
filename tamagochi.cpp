#include <iostream>
#include <thread>
#include <atomic>
#include <vector>
#include "Mascota.h"
#include "Player.h"
#include "Logger.h"

void loopVida(Mascota* pet, std::atomic<bool>& running) {
    auto last = std::chrono::steady_clock::now();
    while (running && pet->isAlive) {
        auto now = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(now - last).count();
        last = now;
        pet->actualizarEstado(dt);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void gestionarMascota(Player& player, std::atomic<bool>& globalRunning) {
    std::string petName;
    std::cout << "Introduce el nombre de la nueva mascota: ";
    std::cin >> petName;

    Mascota pet(petName);
    std::atomic<bool> petRunning(true);
    std::thread hiloVida(loopVida, &pet, std::ref(petRunning));

    while (petRunning && pet.isAlive && globalRunning) {
        int choice;
        std::cout << "\n[" << pet.name << " | 1:Feed | 2:Clean | 3:Play | 9:Nueva | 0:Exit]: ";
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        if (choice == 0) {
            globalRunning = false;
            petRunning = false;
        } else if (choice == 1) {
            player.feedPet(pet);
        } else if (choice == 2) {
            player.cleanPet(pet);
        } else if (choice == 3) {
            player.playWithPet(pet);
        } else if (choice == 9) {
            petRunning = false; // Finaliza la actual para crear otra
        }
    }

    if (hiloVida.joinable()) {
        hiloVida.join();
    }

    if (!pet.isAlive && globalRunning) {
        char resp;
        std::cout << pet.name << " ha muerto. ¿Llamar a otra? (s/n): ";
        std::cin >> resp;
        if (resp == 'n' || resp == 'N') globalRunning = false;
    }
}

int main() {
    Player player("Alice");
    std::atomic<bool> globalRunning(true);

    while (globalRunning) {
        char p;
        std::cout << "¿Crear una mascota? (s/n): ";
        std::cin >> p;
        
        if (p == 's' || p == 'S') {
            gestionarMascota(player, globalRunning);
        } else {
            globalRunning = false;
        }
    }

    std::cout << "Programa finalizado.\n";
    return 0;
}
