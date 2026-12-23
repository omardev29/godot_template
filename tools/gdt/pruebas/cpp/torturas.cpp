#include "torturas.hpp"

namespace juego::ia {
void Enemigo::fuera(int x) { vida += x; golpeado(x, this); Input::get_singleton(); }
}
