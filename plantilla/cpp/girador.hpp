// Ejemplo: un nodo que gira. En Godot sale en "Añadir nodo", como cualquier otro.
#pragma once

using namespace godot;

class Girador : public Node2D {
public:
	[[Range(-10, 10, 0.1)]] double velocidad = 1.0;

	[[Signal]] void vuelta_completa(int vueltas);

	void _process(double delta) {
		rotate(velocidad * delta);
		girado += Math::abs(velocidad * delta);
		if (girado >= Math::TAU) {
			girado -= Math::TAU;
			vuelta_completa(++vueltas);
		}
	}

private:
	double girado = 0.0;
	int vueltas = 0;
};
