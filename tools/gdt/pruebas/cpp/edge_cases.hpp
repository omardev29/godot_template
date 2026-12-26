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
};
