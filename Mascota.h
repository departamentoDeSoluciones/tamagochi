#ifndef MASCOTA_H
#define MASCOTA_H
#include <iostream>
#include <string>
#include <algorithm>
#include <chrono> 
#include <iomanip>  
#include <ctime>
#include <sstream>
#include <thread>
#include <atomic>

struct Mascota {
  std::string name;
  std::string estadoActual;
  bool isAlive ;
  int hun, hap, cle;
  float tiempoAcumulado = 0.0f;
  float intervaloCle = 5.0f;
  Mascota& actualizarEstado(float dt);
  Mascota& die();
  Mascota(std::string name);
  ~Mascota();
};

#endif // !i
