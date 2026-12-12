#include <SDL3/SDL.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_image/SDL_image.h>
#include <game_object.hpp>

class Sprite {
public:
  SDL_Surface *tex = NULL;
  Sprite() = default;
  Sprite(const char *path) { tex = IMG_Load(path); }
  // void load_sprite();
};
