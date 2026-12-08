#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SimpleGameObject.hpp>
#include <glm/ext/vector_float2.hpp>

class player : SimpleGameObject {
public:
  glm::vec2 velocity;
  SDL_Texture *sprite;
  SDL_FRect rect;
  player(int x, int y) : SimpleGameObject(x, y) {
    rect = {position.x, position.y, 100, 100};
    velocity = {0, 0};
  }
  void draw(SDL_Renderer *renderer) { SDL_RenderFillRect(renderer, &rect); }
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
    rect = {position.x, position.y, 100, 100};
  }
};
