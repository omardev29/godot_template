#include "de_extra.h"
class [[Tool]] Recarga : public Node {
	static_assert(PRUEBA == 1 && DE_EXTRA == 1);
public:
	int valor() { return 1; }
	int expuesto = 5;
	[[Storage]] int guardado = 6;
	void _create() override { creado = 1; }
	int get_creado() const { return creado; }
	int get_interno() const { return interno; }
	void set_interno(int v) { interno = v; }
private:
	int creado = 0, interno = 0;
};
