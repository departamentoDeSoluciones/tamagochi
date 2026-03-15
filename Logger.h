#ifndef LOGGER_H
#define LOGGER_H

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
#include "Player.h"
enum class EstadoAnimico { IDLE, STATUS, HAMBRIENTO, SUCIO };
enum class LogEvent {FEED,STATUS,CLEAN,PLAY,PENDING,GAMEOVER,IDLE};
class Logger{
  private:
    static void display(const std::string& m);
    static std::string getTimestamp();
  public:
    static void log (LogEvent event);
    static void log(EstadoAnimico event, Mascota& pet);
    static void log(Mascota& pet);
    static void log(LogEvent event, Player& player, Mascota& pet);
};
#endif // !LOGGER_H
