#include <iostream>
#include <string>
#include "Mascota.h"
#include "Logger.h"
Player:: Player(std::string name) : name(name) {}
Player& Player:: cleanPet(Mascota& pet){
    pet.cle = std::min(100, pet.cle + 20);
    Logger::log(LogEvent::CLEAN, *this, pet);
    return *this;
  }
 Player& Player:: feedPet(Mascota& pet){
    pet.hun = std::max(0, pet.hun- 10);
    pet.hap = std::min(100, pet.hap + 5);
    Logger::log(LogEvent::FEED, *this, pet);
    return *this;
  }
Player& Player:: playWithPet(Mascota& pet){
    pet.hap = std::min(100, pet.hap + 20);
    pet.cle = std::max(0, pet.cle - 10);
    Logger::log(LogEvent::PLAY, *this, pet);
    return *this;
  }
