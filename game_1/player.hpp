#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_scancode.h>
#include <SimpleGameObject.hpp>
#include <SpriteHandler.hpp>
#include <glm/ext/vector_float2.hpp>
#include <iostream>
class player : SimpleGameObject {
public:
  glm::vec2 velocity;
  Sprite sprite;
  float step = 1e-6;
  SDL_FRect rect = {position.x, position.y, 100, 100};
  player(int x, int y) : SimpleGameObject(x, y) {
    rect = {position.x, position.y, 100, 100};
    velocity = {0, 0};
    sprite = Sprite("./assets/player.png");
  }
  void draw(SDL_Renderer *renderer) { SDL_RenderFillRect(renderer, &rect); }
  void inp_handler_buff(const bool *keybuffer, Uint64 delta) { // delta : ns
    position.x += keybuffer[SDL_SCANCODE_D] * step * delta;
    position.x -= keybuffer[SDL_SCANCODE_A] * step * delta;
    position.y += keybuffer[SDL_SCANCODE_S] * step * delta;
    position.y -= keybuffer[SDL_SCANCODE_W] * step * delta;
    if (!sprite.tex)
      rect = {position.x, position.y, 100, 100};
    // std::cout << keybuffer[SDL_SCANCODE_A] * step << "\n";
  }
  void input_handler(SDL_Event &event) {
    switch (event.key.key) {
    case SDLK_W:
      position.y -= 100;
      break;
    case SDLK_A:
      position.x -= 100;
      break;
    case SDLK_S:
      position.y += 100;
      break;
    case SDLK_D:
      position.x += 100;
      break;
    }
    if (!sprite.tex)
      rect = {position.x, position.y, 100, 100};
  }
};
