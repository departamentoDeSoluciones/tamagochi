#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>

const int W = 600;
const int H = 600;

float noise(float x, float y, float t) {
  return (std::sin(x * 0.05 + t) + std::cos(y * 0.05 + t)) * 0.5;
}

int main() {

  sf::RenderWindow ventana(sf::VideoMode(W, H), "Ruido");
  ventana.setFramerateLimit(60);

  sf::Texture texture;
  texture.create(W, H);

  sf::Sprite sprite(texture);
  std::vector<sf::Uint8> pixels(W * H * 4);

  sf::Vector2f pos(W / 2, H / 2);
  float radio = 100.f;

  sf::Clock reloj;
  float t = 0;

  while (ventana.isOpen()) {

    float dt = reloj.restart().asSeconds();

    sf::Event e;
    while (ventana.pollEvent(e)) {
      if (e.type == sf::Event::Closed)
        ventana.close();
    }

    // movimiento
    float vel = 200.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      pos.x += vel * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      pos.x -= vel * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      pos.y += vel * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      pos.y -= vel * dt;

    // limpiar buffer
    std::fill(pixels.begin(), pixels.end(), 0);

    // generar solo dentro del círculo
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {

        float dx = x - pos.x;
        float dy = y - pos.y;

        if (dx * dx + dy * dy <= radio * radio) {

          float n = noise(dx, dy, t);

          int r = (std::sin(n * 3.14f) * 127) + 128;
          int g = (std::cos(n * 3.14f) * 127) + 128;
          int b = (std::sin(n * 6.28f) * 127) + 128;

          int i = (x + y * W) * 4;

          pixels[i + 0] = r;
          pixels[i + 1] = g;
          pixels[i + 2] = b;
          pixels[i + 3] = 255;
        }
      }
    }

    texture.update(pixels.data());

    ventana.clear();
    ventana.draw(sprite);
    ventana.display();

    t += dt * 2.0f; // animación estable
  }
}
