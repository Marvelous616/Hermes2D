#pragma once
#include <glm/ext/vector_float2.hpp>
#include <glm/glm.hpp>

class collider {
  int width;
  int height;
  glm::vec2 *pos;
  collider(int w, int h, glm::vec2 &pos);
};
