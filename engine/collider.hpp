#include <Drawable.hpp>
#include <SDL3/SDL.h>
#include <SDL3/SDL_rect.h>
#include <glm/ext/vector_float2.hpp>
#include <glm/glm.hpp>

bool overlap(int ax, int aw, int bx, int bw) {
  return (ax <= bx && ax + aw <= bx) || (ax >= bx + bw && ax + aw >= bx + bw);
}

class collider : public Drawable {
public:
  SDL_FRect rect;
  collider(SDL_FRect r) { rect = r; }
  static bool aabb(const collider &a, const collider &b) {
    return overlap(a.rect.x, a.rect.w, b.rect.x, b.rect.w) ||
           overlap(a.rect.y, a.rect.h, b.rect.y, b.rect.h);
  }
  void draw() const {}
};
