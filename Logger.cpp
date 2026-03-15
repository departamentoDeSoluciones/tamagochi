#include <iostream>
#include <string>
#include <chrono> 
#include <iomanip>  
#include <ctime>
#include <sstream>
#include <thread>
#include <atomic>
#include "Mascota.h"
#include "Player.h"
#include "Logger.h"
void Logger::display(const std::string& m) {
  std::cout << getTimestamp() << m << std::endl;
    std::thread([=]() {
        std::this_thread::sleep_for(std::chrono::seconds(10));
    std::cout << "\033[s\033[H\033[K\033[u" << std::flush;
    }).detach();
  }
  std::string Logger:: getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    std::stringstream ss;
    ss << "[" << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S") << "] ";
    return ss.str();
  }
void  Logger:: log (Mascota& pet){
   std::string m = pet.name + " Status - Hunger: " + std::to_string(pet.hun) + ", Happiness: " + std::to_string(pet.hap) + ", Cleanliness: " + std::to_string(pet.cle);
    display(m);
}
void Logger:: log (LogEvent event) {
    std::string m;
    switch (event) {
    case LogEvent::GAMEOVER:
        m = "  Game Over.";
        break;
      default:
        m = "Unknown event.";
    }
display(m);
  }
void Logger::log(EstadoAnimico event, Mascota& pet) {
    std::string message;
    switch (event) {
        case EstadoAnimico::IDLE:
            message = pet.name + " observa el vacío del código."; 
            break;
        case EstadoAnimico::HAMBRIENTO:
            message = pet.name + " muerde el aire con desesperación.";
            break;
        default:
            return; // Ruido eliminado
    }
    display(message); // Tu único cout centralizado
}
void Logger::log(LogEvent event, Player& player, Mascota& pet) {
    std::string message;
    switch (event) {
      case LogEvent::FEED:
        message = player.name + " Fed " + pet.name + ". Hunger: " + std::to_string(pet.hun) + ", Happiness: " + std::to_string(pet.hap);
        break;
      case LogEvent::CLEAN:
        message = player.name + " Cleaned " + pet.name + ". Cleanliness: " + std::to_string(pet.cle);
        break;
      case LogEvent::PENDING:
        message = pet.name + " is waiting for an action. What should "  + player.name + " do?";
        break;
      case LogEvent::PLAY:
        message = player.name + " Played with " + pet.name + ". Happiness: " + std::to_string(pet.hap) + ", Cleanliness: " + std::to_string(pet.cle);
        break;
      default:
        message = "Unknown event.";
    }
display(message);    
}
