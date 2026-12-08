#pragma once
#include <game_object.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/glm.hpp>

class SimpleGameObject : GameObject {
public:
  glm::vec2 position;
  SimpleGameObject(int x, int y) { position = {x, y}; }
};
