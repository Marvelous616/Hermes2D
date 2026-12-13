#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_image/SDL_image.h>
#include <game_object.hpp>
#include <iostream>

class Sprite {
public:
  SDL_Texture *tex = NULL;
  Sprite() = default;
  Sprite(SDL_Renderer *renderer, const char *path) {
    tex = IMG_LoadTexture(renderer, path);
    if (!tex) {
      std::cout << "failed to load sprite:" << path << std::endl;
    }
  }
  // void load_sprite();
};
