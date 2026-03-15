#ifndef PLAYER_H
#define PLAYER_H
#include "Mascota.h"
struct Player{
  std::string name;
  Player (std::string name);
  Player& feedPet(Mascota& pet); 
  Player& cleanPet(Mascota& pet);
  Player& playWithPet(Mascota& pet);
};
#endif // !PLAYER_H
