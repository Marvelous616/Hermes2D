#include <game_object.hpp>

class Drawable : public GameObject {
public:
  virtual void draw() const {};
};
