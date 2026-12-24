// Sin `using namespace godot`: ni hace falta, ni se cuela el de otros ficheros. Estos dos
// nombres existen en Godot, y con un using serian ambiguos.
#pragma once

struct Timer {
	int mio = 1;
};
struct Range {
	int mio = 2;
};

class SinUsing : public godot::Node2D {
public:
	godot::String texto = "hola";
	godot::Ref<godot::Texture2D> imagen;
	[[Range(0, 5)]] int n = 3;

	[[Signal]] void avisa(godot::Node *quien, const godot::String &que);

	int suma(godot::Vector2i v = godot::Vector2i(1, 2)) { return v.x + v.y + Timer().mio + Range().mio; }
	void lanza() { avisa(this, texto); }
};
