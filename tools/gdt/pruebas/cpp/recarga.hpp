#pragma once
#include "de_extra.h"
using namespace godot;

class [[Tool]] Recarga : public Node {
	static_assert(PRUEBA == 1 && DE_EXTRA == 1);
public:
	int valor() { return 1; }
	int expuesto = 5;
	[[Setter(set_doble)]] int doble = 1; // el metodo va despues, a proposito
	void set_doble(int v) { doble = v * 2; }
	[[Storage]] int guardado = 6;
	void _create() override { creado = 1; }
	int get_creado() const { return creado; }
	int get_interno() const { return interno; }
	void set_interno(int v) { interno = v; }
private:
	int creado = 0, interno = 0;
};
class Normal : public Node2D {
public:
	int valor = 3;
	void _ready() { UtilityFunctions::printerr("ERROR: una clase sin [[Tool]] se ha ejecutado en el editor"); }
};
class [[Global]] Partida : public Node {
public:
	int puntos = 7;
	void sumar(int n) { puntos += n; }
	int pasos = 0;
	bool lista = false;
	void _ready() { lista = true; }
	void _process(double) { pasos++; }
};
// Se crea despues de Partida y la usa desde C++.
class [[Global]] Sonido : public Node {
public:
	int visto = 0;
	void _ready() { visto = gdt::global<Partida>()->lista ? gdt::global<Partida>()->puntos : -1; }
	static int desde_cpp() { gdt::global<Partida>()->sumar(1); return gdt::global<Partida>()->puntos; }
};
