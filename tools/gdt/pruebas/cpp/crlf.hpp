#pragma once
class Crlf : public godot::Node {
public:
	int a = 1; // hola \
	int b = 2;
	godot::String c = "one\
two";
	int d = 4;
	[[Signal]] void s(int x);
};
