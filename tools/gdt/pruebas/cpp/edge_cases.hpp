#pragma once
// Cada línea es un fallo que tuvo gdt.
#include <vector>
using namespace godot;

class EdgeCases : public Node {
public:
	[[Range(0, 10, "or_greater")]] int volume = 1;
	[[File("*.png", "*.jpg")]] String picture;
	[[Items("Player U", "CPU")]] int team = 0;
	[[Group(U"Números")]] int counted = 1;
	int marked [[maybe_unused]] = 4;
#ifdef __GNUC__
	__attribute__((noinline))
#endif
	int traced() { return 1; }
	int after_traced() { return 2; }
	template <class T>
	void constrained(T t) requires requires(T u) { u + 1; } {}
	int after_block() { return 3; }
	static constexpr int X = 1, Y = 2;
#ifndef _MSC_VER // Visual Studio no la compila
	bool less = 1 < 2, lesser = X < 3, greater = Y > 2; // no es la plantilla X<3, greater = Y>
#endif
	enum Mode { MODE_A, MODE_B };
	enum Mode mode_field = MODE_B;
	enum { ANON_A, ANON_B } anonymous = ANON_B;
	struct { int inner = 6; } nested;
	class Node *get_self() { return this; }
};

namespace edge::inline v1 {
class SpacedBase : public godot /* } */ :: Node {
public:
	int x = 5;
};
}

template <class T, class U>
struct Couple {
	T *t = nullptr;
	U u{};
};
class NotANode : public Couple<Node, EdgeCases *> {
public:
	std::vector<int> x;
	template <bool B>
	struct If {};
	If<sizeof(int) <= 8> condition;
};

// Una clase hija repite nombres de la madre, de la suya o de Godot. Desde 4.8 no se registran otra vez.
class Animal : public Node2D {
public:
	int age = 1;
	[[Setter(set_legs)]] int legs = 4;
	virtual String sound() { return "..."; }
	String kind() { return "animal"; }
	virtual void set_legs(int v) { legs = v; }
};
class Dog : public Animal {
public:
	[[Setter(set_legs)]] int paws = 0;
	String sound() override { return "woof"; }
	void set_legs(int v) override { legs = v * 2; paws = v; }
	String call_kind() { return Animal::kind(); }
};
class Puppy : public Dog {
public:
	String sound() final { return "yip"; }
	String kind() { return "puppy"; } // no es virtual: GDScript sigue llamando a la de Animal, y avisa
};
