#pragma once
#include "util/caja.hpp"
#include <map>
#include <string>
#include <vector>
using namespace godot;

// class Falsa : public Node { }; /* { */
#define CUADRADO(x) ((x) * (x))
struct Datos : public std::vector<int> { int n = 3; };
namespace juego::ia {
enum class Estado { Quieto, Corriendo };
template <class T> class Plantilla : public Node { T t; };
class Enemigo;
class [[Tool]] Enemigo final : public CharacterBody2D, public util::Caja<int> {
	int secreto{ 7 };
	const char *raw = R"x(class Trampa : public Node { "}" )x";
public:
	Enemigo() : util::Caja<int>{ 3 }, secreto{ 9 } { vida = CUADRADO(5); }
	~Enemigo() = default;
	static constexpr int MAXIMO = 10;
	[[nodiscard]] int doble(int x) const noexcept { return x * 2; }
	void solape(int) {}
	void solape(float) {}
	template <class T> T generico(T x) { return x; }
	void interno(std::vector<int> v) {}
	auto deducido(int a = 5, const String &s = "a,b", Node *n = nullptr) -> int { return a + (int)s.length() + (n ? 100 : 0); }
	static int estatico(int a) { return a + 1; }
	bool operator==(const Enemigo &o) const { return this == &o; }
	int operator()(int a) { return a; }
	void (*puntero)(int) = nullptr;
	int vida = 1, mana{ 2 }, matriz[3] = { 1, 2, 3 };
	std::map<String, int> tabla;
	unsigned bits : 3 = 1;
	const int fijo = 1'000;
	Vector2 pos = Vector2(1, 2);
	[[Items("Quieto,Corriendo")]] Estado estado = Estado::Corriendo;
	[[Range(0, 100, 5), Group("Ajustes")]] float velocidad = 12.5f;
	[[Hidden]] int oculto = 4;
	Ref<Texture2D> textura;
	TypedArray<Node2D> amigos;
	Node2D *objetivo = nullptr;
	[[Signal]] void golpeado(int dano, Node *quien);
	[[Signal]] void muerto();
#ifdef NUNCA
	int no_existe = 3;
	void tampoco() {}
#endif
	void fuera(int x);
	virtual void _physics_process(double d) override {}
	struct Dentro { int a; } dentro;
	enum { A, B };
	using Alias = int;
private:
	int privado = 3;
	[[Storage]] int guardado = 11;
};

class Base2 : public RefCounted { public: int base() { return 1; } };
class Jefe : public Base2 { public: int fase = 2; };
} // namespace
