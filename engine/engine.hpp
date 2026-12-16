#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>
#include <game_object.hpp>

class Engine {
public:
  bool is_running;
  bool init = false;
  SDL_Window *window = nullptr;
  SDL_Renderer *renderer = nullptr;
  SDL_Texture *render_target = nullptr;
  bool window_renderer_init = false;
  int logical_width, logical_height;
  int output_width = 2560, output_height = 1600;
  int frame_rate_cap;
  bool frame_rate_is_fixed;

  Engine() {
    window_renderer_init =
        SDL_CreateWindowAndRenderer("Hermes2D", output_width, output_height,
                                    SDL_WINDOW_FULLSCREEN, &window, &renderer);
    if (!window_renderer_init) {
      SDL_Log("SDL: Couldn't create window/render: %S", SDL_GetError());
      SDL_Quit();
      init = false;
    }
    SDL_SetRenderLogicalPresentation(renderer, output_width, output_height,
                                     SDL_LOGICAL_PRESENTATION_LETTERBOX);
    is_running = true; // add/def a timer;
    render_target = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                      SDL_TEXTUREACCESS_TARGET, logical_width,
                                      logical_height);
    SDL_SetTextureScaleMode(render_target, SDL_SCALEMODE_NEAREST);
  }
  void run();
};
