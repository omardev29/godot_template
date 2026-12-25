// Ejemplo: un nodo que gira. En Godot sale en "Añadir nodo", como cualquier otro.
#pragma once

using namespace godot;

class Spinner : public Node2D {
public:
	[[Range(-10, 10, 0.1)]] double speed = 1.0;

	[[Signal]] void turn_completed(int turns);

	void _process(double delta) {
		rotate(speed * delta);
		turned += Math::abs(speed * delta);
		if (turned >= Math::TAU) {
			turned -= Math::TAU;
			turn_completed(++turns);
		}
	}

private:
	double turned = 0.0;
	int turns = 0;
};
