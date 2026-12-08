#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SimpleGameObject.hpp>

int main(int argc, char *argv[]) {
  SimpleGameObject player = SimpleGameObject(100, 100);

  SDL_SetAppMetadata("hermes2d", "0.0", "com.dainsleif.hermes2d");

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL: Initialization failed %s", SDL_GetError());
    return 1;
  }

  SDL_Window *window = nullptr;
  SDL_Renderer *renderer = nullptr;
  int width = 1920;
  int height = 1080;

  if (!SDL_CreateWindowAndRenderer("renderer", width, height,
                                   SDL_WINDOW_RESIZABLE, &window, &renderer)) {
    SDL_Log("SDL: Couldn't create window/render: %S", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_SetRenderLogicalPresentation(renderer, width, height,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);

  bool running = true;

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      case SDL_EVENT_KEY_DOWN:
        if (event.key.repeat)
          break;
        switch (event.key.key) {
        case SDLK_W:
          player.position.y -= 100;
          break;
        case SDLK_A:
          player.position.x -= 100;
          break;
        case SDLK_S:
          player.position.y += 100;
          break;
        case SDLK_D:
          player.position.x += 100;
          break;
        }
      }
    }
    SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, 1);
    SDL_RenderClear(renderer);
    // draw ze square
    SDL_SetRenderDrawColorFloat(renderer, 1, 1, 1, 1);
    SDL_FRect rect{player.position.x, player.position.y, 100, 100};
    SDL_RenderFillRect(renderer, &rect);
    SDL_RenderPresent(renderer);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
