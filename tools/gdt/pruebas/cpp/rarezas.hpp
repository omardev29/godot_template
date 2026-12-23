// C++ correcto que alguna vez confundió a gdt. Cada caso fue un fallo real.
#pragma once
#include <functional>
#define RARA_SUELTA
#define RARA_LISTA(X) \
	/* un comentario { */ \
	X(class Mal : public Node {)
#define APERTURA "/* no es un comentario"
// barra final doble \\
#include <functional>
#include <vector>
#include <map>
using namespace godot;

// 1. operadores: el miembro siguiente no debe perderse
class RaraUno : public Node {
public:
	bool operator<(const RaraUno &o) const { return this < &o; }
	int tras_menor = 1;
	RaraUno &operator<<(int) { return *this; }
	int tras_desplaza = 2;
	// 2. identificadores con eñe
	int tamaño = 3;
	[[Group("Números")]] int vida = 4;
	[[Subgroup("Más")]] int sub = 5;
	// 3. valor por defecto con plantilla y con comentario dentro
	int f(int a = std::max<int>(1, 2), int b = 3 /* tres */ + 1) { return a + b; }
	int g(godot::Vector2, const godot::String) { return 1; }
	int _interno = 5;
};
// 4. struct tambien vale
struct RaraDos : public Node { int publico = 1; };
class RaraTres : public Node {
public:
	friend bool operator==(const RaraTres &a, const RaraTres &b) { return &a == &b; }
	int tras_amiga = 1;
	Error (*al_fallar)(int) = nullptr;
	int tras_puntero = 1;
	template <class T> struct Par { T a, b; };
	int tras_plantilla = 1;
	void _create(int con_parametros) { x = con_parametros; } // no es el _create de gdt
	int x = 1;
	[[Setter(poner), Getter(_leer)]] int privados = 0;
	int uso_final() { return 1; }
	RARA_SUELTA
private:
	void poner(int v) { privados = v * 2; }
	int _leer() const { return privados + 1; }
};
class alignas(16) RaraCuatro : public Node { public: int y = 1; };
// 5. abstracta
class Base5 : public Node { public: virtual int h() = 0; };
class Hija5 : public Base5 { public: int h() override { return 5; } };
// 7. señal, parámetros y métodos con acentos
class RaraSiete : public Node2D {
public:
	int daño = 7;
	[[Signal]] void terminó(int año);
	int sumar_año(int año = 1) { return año + daño; }
	void lanzar() { terminó(2027); }
	String literal() { return String::utf8("áéí"); }
	int con_getter() const { return 77; }
	[[Getter(con_getter), Setter(set_z_index)]] int heredado = 0; // set_z_index es de CanvasItem
};
// 8. un #if con las llaves cuadradas: se miran las dos ramas
class RaraOcho : public Node {
public:
#ifdef NO_DEFINIDO
	void solo_a() {}
#else
	int solo_b() { return 8; }
#endif
#if 0
	esto no es C++ { { {
#endif
	int final_ocho = 8;
};
// 9. no es la Timer de Godot, sino la suya
namespace propio { class Timer { public: virtual ~Timer() {} int t = 9; }; }
class NoEsNodo : public propio::Timer { public: int q = 0; };
// 6. destructor propio y _create
class RaraSeis : public Node { public: void _create() { k = 6; } ~RaraSeis() {} int k = 0; };
// 10. declaraciones retorcidas: ninguna debe perderse ni llevarse a la siguiente
#define HACE(x) x
struct Mixin { int de_mixin = 1; };
class RaraRet : public Node2D, public Mixin {
public:
	auto trail(int a) const -> int { return a; }
	int (*cb)(int) = nullptr;
	std::function<int(int)> fn;
	static constexpr int X = 4;
	static int contador;
	enum { A1, B1 } modo = A1;
	int tras_enum = 1;
	int mil = 1'000;
	char llave = '{';
	String crudo = R"x(} )" { )x";
	int tras_crudo = 2;
	[[nodiscard]] int nd() const noexcept(true) { return 1; }
	RaraRet() : mil{ 2000 }, lleno{ 1, 2 } { mil++; }
	~RaraRet() override = default;
	Vector2 lleno{};
	int arr[3] = { 1, 2, 3 };
	int tras_arr{};
	int desp(int a = 1 << 3, bool b = 1 < 2, int c = 3) { return a + b + c; }
	Vector2 vv(Vector2 v = { 1, 2 }, int k = 3) { return v * k; }
	Vector2 vw(Vector2 v = Vector2(1, 2), Array a = Array()) { return v; }
	operator bool() const { return true; }
	explicit operator int() const { return 3; }
	int operator()(int a) { return a; }
	int operator[](int a) { return a; }
	int tras_ops = 9;
	std::map<int, std::map<int, int>> mm;
	int tras_mm = 10;
	template <class T, class = std::enable_if_t<(sizeof(T) > 1)>> T gen(T a) { return a; }
	template <int N = (3 > 2)> int gen2() { return N; }
	int tras_gen = 11;
	int final_ = 1; unsigned int ui = 3; long long ll = 4; float ff = 1.5f;
	const String &ref_ret() const { return crudo; }
	void punteros(const char *const *p, int **q) {}
	HACE(int de_macro = 3;)
	int tras_macro = 4;
	class Interna : public RefCounted { public: int z = 1; };
	friend class RaraOtra;
	using Alias = int;
	Alias ali = 7;
	inline static int estat = 3;
	mutable int mut = 1;
	alignas(8) int alineado = 8;
	int uno = 1, *dos = nullptr, tres = 3;
	virtual void puro_no() {}
	Callable cc = Callable(this, "nd");
	[[Range(0, 10), Group("G, con coma")]] int g1 = 1;
	[[Signal]] void sin_args();
	[[Signal]] void cosas(const Dictionary &d, TypedArray<Node> a = TypedArray<Node>());
	[[Signal]] void con_cuerpo(int a) {}
	int tras_signal = 12;
protected:
	int prot = 1;
};
inline int RaraRet::contador = 0;
class RaraOtra : public RaraRet { public: int hija = 5; void solo_decl(int a); };
namespace a::b { inline namespace c { class RaraEnNs : public ::godot::Node { public: RaraRet *r = nullptr; ::RaraOtra *o = nullptr; }; } }
template <class T> class RaraPlant : public Node { public: T t; };
class RaraAdel;
class RaraAdel final : public Node { public: RaraAdel *otro = nullptr; };
