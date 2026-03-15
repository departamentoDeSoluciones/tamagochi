#include <iostream>
#include <string>
#include <algorithm>
#include <chrono> 
#include <iomanip>  
#include <ctime>
#include <sstream>
#include <thread>
#include <atomic>
#include "Mascota.h"
#include "Logger.h"
  Mascota& Mascota:: actualizarEstado(float dt){
  tiempoAcumulado += dt;
  if(rand() % 100<10) { 
    Logger::log(EstadoAnimico::IDLE, *this);
  }
    while (tiempoAcumulado >= intervaloCle) {
      cle = std::max(0, cle - 20);
      hun = std::min(100, hun + 20);
      hap = std::max(0, hap - 20);
      tiempoAcumulado -= intervaloCle;
    }
    if(cle <= 0){
      isAlive = false;};
    return *this;
}
  Mascota& Mascota::die(){
        isAlive = false;
        Logger::log(LogEvent::GAMEOVER);
        return *this;
      };
  Mascota::Mascota(std::string name) : isAlive(true), name(name), hun(0), hap(100), cle(100) {
        if ( cle <= 0) {
        die();
    };
  };
  Mascota:: ~Mascota() {
        isAlive = false;
        }
