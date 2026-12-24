#pragma once
class Crlf : public godot::Node {
public:
	int a = 1; // hola \
	int b = 2;
	[[Signal]] void s(int x);
};
