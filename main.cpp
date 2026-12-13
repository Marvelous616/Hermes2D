#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <SimpleGameObject.hpp>
#include <player.hpp>

int main(int argc, char *argv[]) {

  SDL_SetAppMetadata("hermes2d", "0.0", "com.dainsleif.hermes2d");

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL: Initialization failed %s", SDL_GetError());
    return 1;
  }

  SDL_Window *window = nullptr;
  SDL_Renderer *renderer = nullptr;
  int width = 2560;
  int height = 1600;

  if (!SDL_CreateWindowAndRenderer("renderer", width, height,
                                   SDL_WINDOW_RESIZABLE | SDL_WINDOW_FULLSCREEN,
                                   &window, &renderer)) {
    SDL_Log("SDL: Couldn't create window/render: %S", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_SetRenderLogicalPresentation(renderer, width, height,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);

  bool running = true;
  Uint64 last = SDL_GetTicksNS(), now, frame_time;
  Uint64 frame_cap = 16 * 1e6; // 16ms ~ 60fps
  SDL_Texture *target = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                          SDL_TEXTUREACCESS_TARGET, 512, 320);
  SDL_SetTextureScaleMode(target, SDL_SCALEMODE_NEAREST);
  player p1 = player(100, 100, renderer);
  while (running) {
    now = SDL_GetTicksNS();
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
        //      case SDL_EVENT_KEY_DOWN:
        //        if (event.key.repeat)
        //          break;
      }
    }
    const bool *keybuff = SDL_GetKeyboardState(NULL);
    frame_time = now - last;
    p1.inp_handler_buff(keybuff, frame_time);

    SDL_SetRenderTarget(renderer, target);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    p1.draw(renderer);
    SDL_SetRenderTarget(renderer, nullptr);
    SDL_RenderTexture(renderer, target, nullptr, nullptr);
    SDL_RenderPresent(renderer);

    if ((frame_time) < frame_cap) {
      // SDL_DelayPrecise(frame_cap - frame_time); //frame rate cap
    }
    last = now;
  }
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
