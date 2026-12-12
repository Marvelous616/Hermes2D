#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_keyboard.h>

class InputHandler {
public:
  const bool *keyboard_buffer;
  const bool *get_keyboard_state() { return SDL_GetKeyboardState(NULL); }
};
