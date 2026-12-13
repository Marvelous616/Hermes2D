#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_surface.h>
#include <SimpleGameObject.hpp>
#include <SpriteHandler.hpp>
#include <glm/ext/vector_float2.hpp>
#include <iostream>
class player : public SimpleGameObject {
public:
  glm::vec2 velocity;
  Sprite sprite;
  float step = 1e-6;
  SDL_FRect rect = {position.x, position.y, 32, 32};
  player(int x, int y, SDL_Renderer *renderer) : SimpleGameObject(x, y) {
    rect = {position.x, position.y, 32, 32};
    velocity = {0, 0};
    sprite = Sprite(renderer, "game_1/assets/player.png");
    SDL_SetTextureScaleMode(sprite.tex, SDL_SCALEMODE_NEAREST);
  }
  void draw(SDL_Renderer *renderer) {
    // SDL_RenderFillRect(renderer, &rect);
    SDL_RenderTexture(renderer, sprite.tex, nullptr, &rect);
  }
  void inp_handler_buff(const bool *keybuffer, Uint64 delta) { // delta : ns
    position.x += keybuffer[SDL_SCANCODE_D] * step * delta;
    position.x -= keybuffer[SDL_SCANCODE_A] * step * delta;
    position.y += keybuffer[SDL_SCANCODE_S] * step * delta;
    position.y -= keybuffer[SDL_SCANCODE_W] * step * delta;
    rect = {position.x, position.y, 32, 32};
    // std::cout << keybuffer[SDL_SCANCODE_A] * step << "\n";
  }
};
