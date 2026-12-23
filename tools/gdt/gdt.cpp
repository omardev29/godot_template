// gdt — la herramienta de godot_template.
//
//   gdt new <carpeta>                      crea un juego
//   gdt build [objetivo] [debug|release]   compila el C++ (por defecto: este PC, debug)
//   gdt watch                              recompila al guardar; el editor recarga solo
//   gdt update [rama|commit]               pone los workflows del juego a la última versión
//   gdt eject                              copia los workflows dentro, para personalizarlos
//   gdt gen                                solo transpila
//
// Se ejecuta en la raíz del juego. Compilarlo:  c++ -std=c++20 -O2 gdt.cpp -o gdt
//
// REGLA DE DISEÑO DEL TRANSPILADOR: el C++ del juego llega TAL CUAL al compilador. gdt solo mira las clases
// que heredan de una de Godot, y ahí hace dos cosas: insertar GDT_CLASS(...) tras la '{' y
// poner cuerpo a las [[Signal]]. Los nombres de los miembros públicos van a register.cpp,
// y es el compilador quien decide cuáles se pueden exponer (ver gdt.hpp). Ante la duda, no
// tocar: un miembro sin exponer se ve enseguida; un C++ mal reescrito, no.

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;
using std::string;
using std::vector;

struct Error {
	string msg;
};

static string leer(const fs::path &p) {
	std::ifstream f(p, std::ios::binary);
	if (!f) {
		throw Error{ "no se puede leer " + p.string() };
	}
	std::stringstream s;
	s << f.rdbuf();
	return s.str();
}

// Para lo que va DENTRO de un fichero: siempre UTF-8 y con '/'. En Windows, generic_string() usa
// la codificación del sistema y rompería C:/Users/José.
static string utf8(const fs::path &p) {
	const auto u = p.generic_u8string();
	return string(u.begin(), u.end());
}

// Solo si cambia: así no se recompila lo que no hace falta.
static void escribir(const fs::path &p, const string &t) {
	if (fs::exists(p) && leer(p) == t) {
		return;
	}
	fs::create_directories(p.parent_path());
	std::ofstream f(p, std::ios::binary);
	f << t;
	if (!f.flush()) {
		throw Error{ "no se puede escribir " + p.string() };
	}
}

// ─── Lexer ───────────────────────────────────────────────────────────────────
// Tokens con su posición. Comentarios, cadenas y directivas no producen falsos tokens.
struct Tok {
	string s;
	size_t a, b;
	int linea;
	bool ident() const { return isalpha((unsigned char)s[0]) || s[0] == '_' || (unsigned char)s[0] >= 0x80; }
};

struct Fuente {
	fs::path ruta; // relativa al juego
	string txt;
	vector<Tok> t;
	vector<vector<Tok>> otras_ramas; // de un #if cuyas llaves no cuadran: ver el final de lex()

	[[noreturn]] void error(size_t i, const string &m) const {
		throw Error{ ruta.generic_string() + ":" + std::to_string(i < t.size() ? t[i].linea : 1) + ": error: " + m };
	}

	void lex() {
		size_t i = 0, n = txt.size();
		int l = 1;
		auto avanzar = [&](size_t hasta) {
			for (hasta = std::min(hasta, n); i < hasta; i++) {
				l += txt[i] == '\n';
			}
		};
		auto tok = [&](size_t fin) {
			fin = std::min(fin, n);
			t.push_back({ txt.substr(i, fin - i), i, fin, l });
			avanzar(fin);
		};
		// Los bytes >= 0x80 son UTF-8: `tamaño` es un identificador válido.
		auto palabra = [&](char c) { return isalnum((unsigned char)c) || c == '_' || (unsigned char)c >= 0x80; };
		// Cuánto ocupa un '\\' que une esta línea con la siguiente; 0 si no lo es.
		auto union_linea = [&](size_t j) -> size_t {
			return txt[j] != '\\' ? 0 : !txt.compare(j, 2, "\\\n") ? 2 : !txt.compare(j, 3, "\\\r\n") ? 3 : 0;
		};
		struct Directiva {
			string nombre, resto;
			size_t tok; // cuántos tokens había antes
		};
		vector<Directiva> dirs;
		bool inicio = true; // ¿solo espacios desde el principio de la línea?
		while (i < n) {
			char c = txt[i];
			if (c == '\n') {
				inicio = true;
				avanzar(i + 1);
				continue;
			}
			if (isspace((unsigned char)c)) {
				i++;
				continue;
			}
			if (!txt.compare(i, 2, "//")) {
				while (i < n && txt[i] != '\n') {
					avanzar(i + std::max<size_t>(1, union_linea(i)));
				}
				continue;
			}
			if (!txt.compare(i, 2, "/*")) {
				size_t e = txt.find("*/", i + 2);
				avanzar(e == string::npos ? n : e + 2);
				continue;
			}
			if (c == '#' && inicio) {
				const size_t desde = i;
				while (i < n && txt[i] != '\n' && txt.compare(i, 2, "/*") && txt.compare(i, 2, "//")) {
					if (txt[i] == '"') { // #define URL "http://..." no abre un comentario
						size_t e = i + 1;
						while (e < n && txt[e] != '"' && txt[e] != '\n') {
							e += txt[e] == '\\' ? 2 : 1;
						}
						avanzar(e < n && txt[e] == '"' ? e + 1 : e);
					} else {
						avanzar(i + std::max<size_t>(1, union_linea(i)));
					}
				}
				std::istringstream d(txt.substr(desde + 1, i - desde - 1));
				Directiva x{ "", "", t.size() };
				d >> x.nombre >> x.resto;
				dirs.push_back(x);
				continue;
			}
			inicio = false;
			if (c == '"' || c == '\'') {
				size_t e = i + 1;
				while (e < n && txt[e] != c && txt[e] != '\n') {
					e += txt[e] == '\\' ? 2 : 1;
				}
				tok(e + 1);
			} else if (palabra(c)) {
				size_t e = i;
				bool num = isdigit((unsigned char)c);
				while (e < n && (palabra(txt[e]) || (num && (txt[e] == '.' || (txt[e] == '\'' && e + 1 < n && palabra(txt[e + 1])))))) {
					e++;
				}
				const string pre = txt.substr(i, e - i);
				if (e < n && txt[e] == '"' && (pre == "R" || pre == "LR" || pre == "uR" || pre == "UR" || pre == "u8R")) { // R"delim( ... )delim"
					size_t p = txt.find('(', e);
					size_t f = p == string::npos ? p : txt.find(")" + txt.substr(e + 1, p - e - 1) + "\"", p);
					tok(f == string::npos ? n : f + (p - e - 1) + 2);
				} else {
					tok(e);
				}
			} else if (!txt.compare(i, 2, "[[") || !txt.compare(i, 2, "::") || !txt.compare(i, 2, "->")) {
				tok(i + 2);
			} else {
				tok(i + 1);
			}
		}

		// #if / #else: gdt no sabe qué rama se compilará. Si las llaves cuadran dentro de cada
		// una se miran todas (el compilador descarta lo que no exista). Si no cuadran, como en
		//     #ifdef X / class A : public B { / #else / class A : public C { / #endif
		// solo se mira la primera. Lo que está en un `#if 0` nunca.
		struct Grupo {
			vector<size_t> cortes; // dónde empieza cada rama
			bool cero;
		};
		vector<Grupo> pila;
		vector<bool> fuera(t.size() + 1, false);
		for (auto &d : dirs) {
			if (d.nombre.rfind("if", 0) == 0) {
				pila.push_back({ { d.tok }, d.nombre == "if" && d.resto == "0" });
			} else if (pila.empty()) {
				continue;
			} else if (d.nombre.rfind("el", 0) == 0) {
				pila.back().cortes.push_back(d.tok);
			} else if (d.nombre == "endif") {
				Grupo g = pila.back();
				pila.pop_back();
				g.cortes.push_back(d.tok);
				bool cuadran = true;
				for (size_t b = g.cero ? 1 : 0; b + 1 < g.cortes.size(); b++) {
					int llaves = 0;
					for (size_t k = g.cortes[b]; k < g.cortes[b + 1]; k++) {
						llaves += fuera[k] ? 0 : t[k].s == "{" ? 1 : t[k].s == "}" ? -1 : 0;
						cuadran = cuadran && llaves >= 0;
					}
					cuadran = cuadran && llaves == 0;
				}
				bool usada = false;
				for (size_t b = 0; b + 1 < g.cortes.size(); b++) {
					const bool quitar = (g.cero && b == 0) || (!cuadran && usada);
					usada = usada || !quitar;
					if (quitar && !(g.cero && b == 0)) {
						otras_ramas.emplace_back(t.begin() + g.cortes[b], t.begin() + g.cortes[b + 1]);
					}
					for (size_t k = g.cortes[b]; quitar && k < g.cortes[b + 1]; k++) {
						fuera[k] = true;
					}
				}
			}
		}
		vector<Tok> v;
		for (size_t k = 0; k < t.size(); k++) {
			if (!fuera[k]) {
				v.push_back(t[k]);
			}
		}
		t.swap(v);
	}

	bool es(size_t i, const char *s) const { return i < t.size() && t[i].s == s; }

	// i está en un abridor; devuelve su cierre.
	size_t cierre(size_t i) const {
		const string ab = t[i].s, ce = ab == "{" ? "}" : ab == "(" ? ")" : "]";
		int d = 0;
		for (size_t k = i; k < t.size(); k++) {
			if (ab == "[" || ab == "[[") {
				d += es(k, "[[") ? 2 : es(k, "[") ? 1 : es(k, "]") ? -1 : 0;
			} else {
				d += t[k].s == ab ? 1 : t[k].s == ce ? -1 : 0;
			}
			if (d == 0) {
				return k;
			}
		}
		error(i, "falta el cierre de '" + ab + "'");
	}
	// El texto de los tokens [a,b), en una línea y sin comentarios: acaba dentro de una macro.
	string trozo(size_t a, size_t b) const {
		string r;
		for (size_t k = a; k < b; k++) {
			r += (k > a && t[k].a != t[k - 1].b ? " " : "") + t[k].s;
		}
		return r;
	}
};

// ─── Clases ──────────────────────────────────────────────────────────────────
struct Edicion {
	size_t a, b;
	string s;
};

struct Clase {
	size_t f; // índice de fichero
	string nombre, ns, base, base_txt;
	size_t llave, fin;
	bool tool = false, global = false, manual = false; // manual: ya trae su GDCLASS
	bool es_struct = false, publica = false;
	string completo() const { return ns + nombre; }
};

using Attrs = std::map<string, string>;
static const std::set<string> ATRIBUTOS = { "Signal", "Tool", "Global", "Getter", "Setter", "Storage", "Hidden", "Group", "Subgroup", "Category",
	"Items", "Flags", "Range", "File", "Dir", "Multiline", "Password" };
static const std::set<string> RESERVADAS = { "alignas", "alignof", "asm", "auto", "bool", "char", "char8_t", "char16_t", "char32_t", "class",
	"concept", "const", "consteval", "constexpr", "constinit", "decltype", "default", "delete", "double", "enum", "explicit", "extern", "false",
	"final", "float", "friend", "inline", "int", "long", "mutable", "namespace", "noexcept", "nullptr", "operator", "override", "private", "protected",
	"public", "requires", "short", "signed", "sizeof", "static", "static_assert", "struct", "template", "this", "thread_local", "true", "typedef",
	"typename", "union", "unsigned", "using", "virtual", "void", "volatile", "wchar_t" };

// Para un literal que gdt escribe: godot-cpp lee los `const char *` como latin1, y rompería los acentos.
static string nombre_godot(const string &s) {
	const bool ascii = std::all_of(s.begin(), s.end(), [](char c) { return (unsigned char)c < 0x80; });
	return "::godot::StringName(" + (ascii ? "\"" + s + "\"" : "::godot::String::utf8(\"" + s + "\")") + ")";
}

static string comillas(const string &s) {
	return !s.empty() && s[0] == '"' ? s : "\"" + s + "\"";
}

// Lee los [[...]] desde i y lo deja detrás. Los que no son de gdt se ignoran: son del compilador.
static Attrs atributos(const Fuente &F, size_t &i) {
	Attrs r;
	while (F.es(i, "[[")) {
		size_t fin = F.cierre(i);
		for (size_t k = i + 1; k + 1 < fin; k++) {
			if (!F.t[k].ident() || F.es(k + 1, "::") || F.es(k - 1, "::")) {
				continue;
			}
			string n = F.t[k].s, arg;
			size_t aqui = k;
			if (F.es(k + 1, "(")) {
				size_t c = F.cierre(k + 1);
				arg = F.trozo(k + 2, c);
				k = c;
			}
			if (ATRIBUTOS.count(n)) {
				r[n] = arg;
			} else if (isupper((unsigned char)n[0])) { // los estándar van en minúscula
				string l;
				for (auto &a : ATRIBUTOS) {
					l += (l.empty() ? "" : ", ") + a;
				}
				F.error(aqui, "no existe el atributo [[" + n + "]]. Los de gdt son: " + l);
			}
		}
		i = fin + 1;
	}
	return r;
}

// Recorre el ámbito de namespace y apunta las clases candidatas (con base).
static void buscar(const Fuente &F, size_t f, size_t i, size_t fin, const string &ns, vector<Clase> &out, std::set<string> &tipos) {
	while (i < fin) {
		if (F.es(i, "namespace") && !F.es(i ? i - 1 : 0, "using")) {
			size_t k = i + 1;
			string n;
			while (k < fin && !F.es(k, "{") && !F.es(k, ";") && !F.es(k, "=")) {
				if (F.es(k, "[[")) {
					k = F.cierre(k) + 1;
				} else {
					n += F.t[k++].s;
				}
			}
			if (F.es(k, "{")) {
				size_t c = F.cierre(k);
				buscar(F, f, k + 1, c, n.empty() ? ns : ns + n + "::", out, tipos);
				i = c + 1;
				continue;
			}
		}
		if (F.es(i, "extern") && i + 2 < fin && F.es(i + 2, "{")) {
			i += 3; // extern "C" {  — su '}' suelto no molesta
			continue;
		}
		if ((F.es(i, "class") || F.es(i, "struct")) && !(i && (F.es(i - 1, "enum") || F.es(i - 1, ">") || F.es(i - 1, "friend") || F.es(i - 1, "<") || F.es(i - 1, ",")))) {
			size_t k = i + 1;
			Attrs at = atributos(F, k);
			size_t nom = 0;
			while (k < fin && F.t[k].ident()) { // class EXPORT(x) alignas(16) Nombre final
				if (F.es(k + 1, "(")) {
					k = F.cierre(k + 1) + 1;
					continue;
				}
				nom = F.es(k, "final") ? nom : k;
				k++;
			}
			if (nom && (F.es(k, ":") || F.es(k, "{"))) {
				tipos.insert(F.t[nom].s);
			}
			if (nom && F.es(k, ":")) {
				size_t b = k + 1;
				bool pub = F.es(i, "struct");
				while (F.es(b, "public") || F.es(b, "private") || F.es(b, "protected") || F.es(b, "virtual")) {
					pub = F.es(b, "public") || (pub && F.es(b, "virtual"));
					b++;
				}
				size_t e = b;
				while (e < fin && !F.es(e, "{") && !F.es(e, ",") && !F.es(e, ";")) {
					e++;
				}
				size_t ll = e;
				while (ll < fin && !F.es(ll, "{") && !F.es(ll, ";")) {
					ll++;
				}
				if (F.es(ll, "{") && e > b) {
					Clase c;
					c.f = f, c.nombre = F.t[nom].s, c.ns = ns, c.base = F.t[e - 1].s, c.base_txt = F.trozo(b, e);
					c.llave = ll, c.fin = F.cierre(ll), c.tool = at.count("Tool"), c.global = at.count("Global");
					c.es_struct = F.es(i, "struct"), c.publica = pub;
					for (size_t q = ll; q < c.fin; q++) {
						c.manual |= F.es(q, "GDCLASS");
					}
					out.push_back(c);
					i = c.fin + 1;
					continue;
				}
			}
		}
		i = F.es(i, "{") ? F.cierre(i) + 1 : i + 1;
	}
}

// ─── Miembros ────────────────────────────────────────────────────────────────
static string info_propiedad(const Fuente &F, size_t i, Attrs &at) {
	static const std::map<string, string> HINTS = { { "Items", "ENUM" }, { "Flags", "FLAGS" }, { "Range", "RANGE" }, { "File", "FILE" },
		{ "Dir", "DIR" }, { "Multiline", "MULTILINE_TEXT" }, { "Password", "PASSWORD" } };
	string hint = "PROPERTY_HINT_NONE", txt = "\"\"";
	for (auto &[a, h] : HINTS) {
		if (at.count(a)) {
			if (hint != "PROPERTY_HINT_NONE") {
				F.error(i, "una propiedad solo admite uno de estos: Items, Flags, Range, File, Dir, Multiline, Password");
			}
			hint = "PROPERTY_HINT_" + h, txt = comillas(at[a]);
		}
	}
	for (const char *a : { "Items", "Flags", "Range", "Group", "Subgroup", "Category", "Getter", "Setter" }) {
		if (at.count(a) && at[a].empty()) {
			F.error(i, string("a [[") + a + "]] le falta el valor entre paréntesis");
		}
	}
	auto nombre = [&](const char *a) { return at.count(a) ? comillas(at[a]) : string("nullptr"); };
	return "{ ::godot::" + hint + ", " + txt + ", ::godot::PROPERTY_USAGE_" + (at.count("Storage") ? "STORAGE" : "DEFAULT") + ", " +
			nombre("Setter") + ", " + nombre("Getter") + " }";
}

static string procesar(const Fuente &F, const Clase &c, vector<Edicion> &ed, const string &ruta_abs) {
	std::ostringstream o, props; // las propiedades, al final: su [[Setter]] puede ir después del campo
	const string C = c.completo();
	const string fich = utf8(F.ruta);
	string donde; // "cpp/x.hpp:12", para gdt/not_exposed.txt
	// Cuántas veces sale cada nombre seguido de '(' al nivel de la clase: más de una, sobrecarga.
	std::map<string, int> veces;
	for (size_t i = c.llave + 1; i < c.fin; i++) {
		if (F.es(i, "{")) {
			i = F.cierre(i);
		} else if (F.es(i, "(")) {
			veces[F.t[i - 1].s]++;
			i = F.cierre(i);
		}
	}
	bool publico = c.es_struct, crear = false, destruir = false, ctor = false, dtor_propio = false;
	std::set<string> expuestos; // métodos que Godot verá
	vector<std::pair<string, size_t>> accesos; // los de [[Getter]] y [[Setter]], para comprobarlos
	size_t k = c.llave + 1;
	auto fin_decl = [&](size_t i) { // tras una declaración que no interesa
		for (; i < c.fin && !F.es(i, ";"); i++) {
			if (F.es(i, "{") || F.es(i, "(")) {
				i = F.cierre(i);
			}
		}
		return i + 1;
	};
	string pos; // para que un error de register.cpp señale la línea de tu .hpp
	while (k < c.fin) {
		if (F.es(k, ";")) {
			k++;
			continue;
		}
		donde = "\"" + fich + ":" + std::to_string(F.t[k].linea) + "\"";
		pos = "#line " + std::to_string(F.t[k].linea) + " \"" + ruta_abs + "\"\n";
		if ((F.es(k, "public") || F.es(k, "private") || F.es(k, "protected")) && F.es(k + 1, ":")) {
			publico = F.es(k, "public");
			k += 2;
			continue;
		}
		const size_t ini = k;
		Attrs at = atributos(F, k);
		static const std::set<string> OTRAS = { "using", "typedef", "friend", "enum", "struct", "class", "union", "static_assert" };
		if (OTRAS.count(F.t[k].s)) {
			k = fin_decl(k);
			continue;
		}
		bool plantilla = F.es(k, "template");
		if (plantilla) { // template<...> : se salta la lista y se trata como método no exponible
			int d = 0;
			for (k++; k < c.fin; k++) {
				d += F.es(k, "<") ? 1 : F.es(k, ">") ? -1 : 0;
				if (d == 0) {
					break;
				}
			}
			k++;
		}

		// ¿Método o campo? Lo decide el primer '(' fuera de '<>' y antes de '=' o '{'.
		size_t par = 0, p = k;
		int ang = 0;
		for (; p < c.fin; p++) {
			if (F.es(p, "operator")) { // operator<, operator<<, operator()...: su símbolo no abre nada
				p += F.es(p + 1, "(") ? 3 : 1;
				while (p < c.fin && !F.es(p, "(")) {
					p++;
				}
				par = p;
				break;
			}
			if (F.es(p, "<")) {
				ang++;
			} else if (F.es(p, ">")) {
				ang--;
			} else if (F.es(p, "[[")) {
				p = F.cierre(p);
			} else if (F.es(p, "(") && ang <= 0) {
				if (F.es(p - 1, "decltype") || F.es(p - 1, "alignas") || F.es(p - 1, "explicit") || F.es(p - 1, "noexcept") || F.es(p - 1, "requires")) {
					p = F.cierre(p);
					continue;
				}
				par = p;
				break;
			} else if ((F.es(p, "=") || F.es(p, "{") || F.es(p, ";")) && ang <= 0) {
				break;
			}
		}

		if (par) {
			const size_t cpar = F.cierre(par);
			const string N = F.t[par - 1].s;
			const bool dtor = F.es(par - 2, "~"), es_ctor = N == c.nombre && !dtor;
			bool nombre_ok = F.t[par - 1].ident() && !RESERVADAS.count(N) && par - 1 > k && !dtor && !es_ctor;
			for (size_t q = k; q < par; q++) {
				nombre_ok = nombre_ok && !F.es(q, "operator");
			}
			// MACRO(x) sin ';' detrás: no es una declaración, y no debe llevarse la siguiente.
			static const std::set<string> SIGUE = { ";", "{", ":", "=", "->", "const", "noexcept", "override", "final", "&", "[[", "requires", "volatile" };
			if (par - 1 == k && !es_ctor && cpar + 1 < c.fin && !SIGUE.count(F.t[cpar + 1].s)) {
				k = cpar + 1;
				continue;
			}
			ctor = ctor || es_ctor;
			dtor_propio = dtor_propio || dtor;

			// Fin: ';' o el cuerpo. En "X() : a{1} { }" la primera llave es de un inicializador.
			size_t e = cpar + 1, cuerpo = 0;
			bool inits = false;
			for (; e < c.fin && !F.es(e, ";"); e++) {
				if (F.es(e, ":")) {
					inits = true;
				} else if (F.es(e, "(") || F.es(e, "[[")) {
					e = F.cierre(e);
				} else if (F.es(e, "{")) {
					if (inits && (F.t[e - 1].ident() || F.es(e - 1, ">"))) {
						e = F.cierre(e);
						continue;
					}
					cuerpo = e;
					e = F.cierre(e);
					break;
				}
			}

			if (nombre_ok) {
				vector<string> args, defs;
				int d = 0;
				size_t desde = par + 1, igual = 0;
				for (size_t q = par + 1; q <= cpar; q++) {
					if (q < cpar && (F.es(q, "(") || F.es(q, "{") || F.es(q, "[") || F.es(q, "[["))) {
						q = F.cierre(q);
						continue;
					}
					// En un valor por defecto, `max<int>(1, 2)` abre; `a < b` no: exige que cierre.
					if (F.es(q, "<")) {
						int h = 0;
						size_t w = q;
						for (; w < cpar; w++) {
							h += F.es(w, "<") ? 1 : F.es(w, ">") ? -1 : 0;
							if (h == 0) {
								break;
							}
						}
						d += h == 0 && w < cpar ? 1 : 0;
					} else if (F.es(q, ">") && d > 0) {
						d--;
					}
					if (F.es(q, "=") && d == 0 && !igual) {
						igual = q;
					}
					if (q == cpar || (F.es(q, ",") && d == 0)) {
						if (q > desde && !(q == desde + 1 && F.es(desde, "void"))) {
							size_t u = (igual ? igual : q) - 1;
							string n = F.t[u].s;
							// Sin nombre ("int", "const String &", "godot::Vector2") se inventa uno.
							const bool tiene = F.t[u].ident() && !RESERVADAS.count(n) && u > desde && !F.es(u - 1, "::") && !F.es(u - 1, "const") && !F.es(u - 1, "]");
							args.push_back(tiene ? n : "arg" + std::to_string(args.size()));
							if (igual) {
								string v = F.trozo(igual + 1, q);
								if (v[0] == '{') {
									defs.clear(); // {} no tiene tipo propio: ese argumento queda obligatorio
								} else {
									defs.push_back(v == "nullptr" ? "::godot::Variant()" : v);
								}
							}
						}
						desde = q + 1, igual = 0;
					}
				}
				string nombres = "{";
				for (auto &a : args) {
					nombres += " \"" + a + "\",";
				}
				nombres += " }";

				if (at.count("Signal")) {
					if (veces[N] > 1) {
						F.error(par - 1, "la señal '" + N + "' está repetida: en Godot cada nombre tiene una sola");
					}
					if (par - 1 == k || !F.es(par - 2, "void")) {
						F.error(par - 1, "la señal '" + N + "' tiene que devolver void");
					}
					string b = " { emit_signal(" + nombre_godot(N);
					for (size_t q = 0; q < args.size(); q++) {
						if (args[q] == "arg" + std::to_string(q)) {
							bool existe = false;
							for (size_t w = par; w < cpar; w++) {
								existe |= F.t[w].s == args[q];
							}
							if (!existe) {
								F.error(par - 1, "ponle nombre a todos los parámetros de la señal '" + N + "'");
							}
						}
						b += ", " + args[q];
					}
					b += "); }";
					size_t a = cuerpo ? cuerpo : e;
					b += string(std::count(F.txt.begin() + F.t[a].a, F.txt.begin() + F.t[e].b, '\n'), '\n');
					ed.push_back({ F.t[a].a, F.t[e].b, b });
					o << pos << "\tGDT_SIGNAL(" << C << ", " << N << ", " << nombres << ")\n";
				} else if (N == "_create" || N == "_destroy") {
					(N == "_create" ? crear : destruir) = true;
					// No son virtuales de Godot. Se admite el "override" por comodidad.
					for (size_t q = cpar; q < (cuerpo ? cuerpo : e); q++) {
						if (F.es(q, "override")) {
							ed.push_back({ F.t[q].a, F.t[q].b, string(8, ' ') });
						}
					}
				} else if (publico && N[0] != '_' && plantilla && !at.count("Hidden")) {
					o << pos << "\tGDT_NOTE(" << C << ", " << N << ", " << donde << ", \"it is a template\")\n";
				} else if (publico && N[0] != '_' && !at.count("Hidden")) {
					expuestos.insert(N);
					o << pos << "\tGDT_METHOD(" << C << ", " << N << ", " << donde << ", "
					  << (veces[N] > 1 ? "\"it is overloaded, and in Godot a name has one method\"" : "\"an #if removes it\"") << ", " << nombres;
					for (auto &v : defs) {
						o << ", " << v;
					}
					o << ")\n";
				}
			}
			k = e + 1;
			continue;
		}

		// Campo(s): "T a = 1, b{2}, c[3];" El nombre es lo que precede a = { [ , ; :
		vector<string> campos;
		size_t e = k;
		bool valor = false, estatico = false;
		ang = 0;
		for (; e < c.fin; e++) {
			estatico |= !valor && F.es(e, "static");
			bool corte = F.es(e, "=") || F.es(e, "{") || F.es(e, "[") || F.es(e, ",") || F.es(e, ";") || (F.es(e, ":") && !valor);
			if (!valor && ang <= 0 && corte && e > k && F.t[e - 1].ident() && !RESERVADAS.count(F.t[e - 1].s)) {
				campos.push_back(F.t[e - 1].s);
				valor = true;
			}
			if (F.es(e, ";")) {
				break;
			}
			if (F.es(e, ",") && ang <= 0) {
				valor = false;
			} else if (F.es(e, "{") || F.es(e, "(") || F.es(e, "[") || F.es(e, "[[")) {
				e = F.cierre(e);
			} else if (!valor) {
				ang += F.es(e, "<") ? 1 : F.es(e, ">") ? -1 : 0;
			}
		}
		const bool marcado = !at.empty() && !at.count("Hidden");
		if (at.count("Signal")) {
			F.error(ini, "[[Signal]] va en un método: [[Signal]] void nombre(int valor);");
		}
		if ((publico || marcado) && !at.count("Hidden") && !(estatico && !marcado)) {
			for (const char *a : { "Getter", "Setter" }) {
				if (at.count(a)) {
					const string v = at[a];
					accesos.push_back({ v.empty() || v[0] != '"' ? v : v.substr(1, v.size() - 2), ini });
				}
			}
			for (const char *g : { "Category", "Group", "Subgroup" }) {
				if (at.count(g)) {
					const string s = "::godot::String::utf8(" + comillas(at[g]) + ")";
					props << (string(g) == "Category" ? "\t::godot::ClassDB::add_property_category(get_class_static(), " + s + ");\n"
												  : "\t::godot::ClassDB::add_property_" + string(g == string("Group") ? "group" : "subgroup") +
										"(get_class_static(), " + s + ", \"\");\n");
				}
			}
			for (auto &n : campos) {
				if (n[0] == '_' && !marcado) {
					continue; // como los métodos: _x es cosa tuya
				}
				props << pos << "\tGDT_PROPERTY(" << C << ", " << n << ", " << donde << ", " << (marcado ? "true" : "false") << ", " << info_propiedad(F, ini, at) << ")\n";
			}
		}
		k = e + 1;
	}

	if ((crear && ctor) || (destruir && dtor_propio)) {
		F.error(c.llave, "la clase '" + c.nombre + "' tiene " + (crear && ctor ? "constructor propio y _create" : "destructor propio y _destroy") + ": usa solo uno");
	}
	for (auto &[n, i] : accesos) {
		if (expuestos.count(n) && veces[n] == 1) {
			continue;
		}
		if (veces.count(n)) {
			F.error(i, "'" + n + "', de [[Getter]] o [[Setter]], tiene que ser un método público, sin '_' delante ni sobrecargas");
		}
		// No está aquí: puede ser heredado. Lo comprueba el compilador.
		o << "#line " << F.t[i].linea << " \"" << ruta_abs << "\"\n\tGDT_INHERITED(" << C << ", " << n << ")\n";
	}
	string ins;
	if (crear || destruir) {
		ins += " public:" + (crear ? " " + c.nombre + "() { _create(); }" : string()) + (destruir ? " ~" + c.nombre + "() { _destroy(); }" : string()) +
				" private:";
	}
	ins += c.es_struct ? " public:" : "";
	auto marcar = [&](size_t donde_va, const string &base) { ed.push_back({ donde_va, donde_va, " GDT_CLASS(" + c.nombre + ", " + base + ")" + ins }); };
	marcar(F.t[c.llave].b, c.base_txt);
	for (auto &rama : F.otras_ramas) { // la misma clase, con otra cabecera en el #else
		for (size_t i = 0; i + 1 < rama.size(); i++) {
			if (rama[i].s != c.nombre || rama[i + 1].s != ":") {
				continue;
			}
			string base;
			bool fin_base = false;
			for (size_t q = i + 2; q < rama.size(); q++) {
				if (rama[q].s == "{") {
					marcar(rama[q].b, base);
					break;
				}
				if (rama[q].s == ",") { // solo la primera base
					fin_base = true;
				} else if (!fin_base && rama[q].s != "public" && rama[q].s != "virtual") {
					base += rama[q].s;
				}
			}
		}
	}
	return "void " + C + "::_bind_methods() {\n" + o.str() + props.str() + "}\n";
}

// ─── game.toml: solo la sección [cpp] ────────────────────────────────────────
// config.py es quien lo valida entero. Aquí basta con leer textos, números y listas.
struct Config {
	string carpeta = "cpp", estandar = "20", activo = "false", auto_includes = "true";
	vector<string> definiciones, includes;
};

static Config leer_config(const fs::path &juego) {
	if (!fs::exists(juego / "game.toml")) {
		throw Error{ "aquí no hay game.toml: ejecuta gdt en la raíz del juego" };
	}
	Config c;
	std::istringstream in(leer(juego / "game.toml"));
	string l, seccion;
	while (std::getline(in, l)) {
		auto limpiar = [](string s) { // quita el comentario, respetando las cadenas
			char q = 0;
			for (size_t i = 0; i < s.size(); i++) {
				if (q) {
					q = s[i] == q ? 0 : q;
				} else if (s[i] == '"' || s[i] == '\'') {
					q = s[i];
				} else if (s[i] == '#') {
					s.resize(i);
				}
			}
			size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
			return a == string::npos ? string() : s.substr(a, b - a + 1);
		};
		l = limpiar(l);
		if (l.empty()) {
			continue;
		}
		if (l[0] == '[') {
			seccion = l;
			continue;
		}
		size_t ig = l.find('=');
		if (seccion != "[cpp]" || ig == string::npos) {
			continue;
		}
		string k = limpiar(l.substr(0, ig)), v = limpiar(l.substr(ig + 1));
		while (v[0] == '[' && v.back() != ']' && std::getline(in, l)) {
			v += limpiar(l);
		}
		vector<string> cadenas;
		for (size_t i = 0; i < v.size(); i++) {
			if (v[i] == '"' || v[i] == '\'') {
				size_t e = v.find(v[i], i + 1);
				if (e == string::npos) {
					break;
				}
				cadenas.push_back(v.substr(i + 1, e - i - 1));
				i = e;
			}
		}
		if (k == "carpeta" && !cadenas.empty()) {
			c.carpeta = cadenas[0];
		} else if (k == "estandar") {
			c.estandar = v;
		} else if (k == "activo") {
			c.activo = v;
		} else if (k == "auto_includes") {
			c.auto_includes = v;
		} else if (k == "definiciones") {
			c.definiciones = cadenas;
		} else if (k == "includes") {
			c.includes = cadenas;
		}
	}
	return c;
}

// ─── Generación ──────────────────────────────────────────────────────────────
// Dónde se compiló: así gdt se encuentra aunque lo copies a tu PATH.
#ifndef GDT_CASA
#define GDT_CASA (fs::path(__FILE__).parent_path())
#endif
static fs::path casa; // tools/gdt

static bool ext(const fs::path &p, std::initializer_list<const char *> l) {
	return std::any_of(l.begin(), l.end(), [&](const char *e) { return p.extension() == e; });
}

static vector<fs::path> fuentes(const fs::path &dir) {
	vector<fs::path> v;
	for (auto &e : fs::recursive_directory_iterator(dir)) {
		if (e.is_regular_file() && ext(e.path(), { ".hpp", ".h", ".hh", ".hxx", ".cpp", ".cc", ".cxx", ".c", ".inl", ".inc", ".ipp", ".tpp" })) {
			v.push_back(e.path());
		}
	}
	std::sort(v.begin(), v.end());
	return v;
}

static const char *EXTENSION = R"([configuration]
entry_symbol = "gdt_entry"
compatibility_minimum = "4.7"
reloadable = true

[libraries]
linux.debug.x86_64 = "bin/game.linux-x86_64.debug.so"
linux.release.x86_64 = "bin/game.linux-x86_64.release.so"
linux.debug.arm64 = "bin/game.linux-arm64.debug.so"
linux.release.arm64 = "bin/game.linux-arm64.release.so"
windows.debug.x86_64 = "bin/game.windows-x86_64.debug.dll"
windows.release.x86_64 = "bin/game.windows-x86_64.release.dll"
windows.debug.arm64 = "bin/game.windows-arm64.debug.dll"
windows.release.arm64 = "bin/game.windows-arm64.release.dll"
macos.debug = "bin/game.macos.debug.dylib"
macos.release = "bin/game.macos.release.dylib"
web.debug.wasm32 = "bin/game.web.debug.wasm"
web.release.wasm32 = "bin/game.web.release.wasm"
android.debug.arm64 = "bin/game.android-arm64.debug.so"
android.release.arm64 = "bin/game.android-arm64.release.so"
android.debug.arm32 = "bin/game.android-arm32.debug.so"
android.release.arm32 = "bin/game.android-arm32.release.so"
android.debug.x86_64 = "bin/game.android-x86_64.debug.so"
android.release.x86_64 = "bin/game.android-x86_64.release.so"
android.debug.x86_32 = "bin/game.android-x86_32.debug.so"
android.release.x86_32 = "bin/game.android-x86_32.release.so"
ios.debug = "bin/game.ios.debug.xcframework"
ios.release = "bin/game.ios.release.xcframework"
)";

static void generar(const fs::path &juego, const Config &cfg) {
	const fs::path dir = juego / cfg.carpeta, sal = juego / "gdt", gen = sal / "gen";
	const bool automatico = cfg.auto_includes != "false";
	if (cfg.activo != "true") {
		throw Error{ "[cpp] activo = false en game.toml" };
	}
	if (!fs::is_directory(dir)) {
		throw Error{ "no existe la carpeta '" + cfg.carpeta + "' ([cpp] carpeta)" };
	}

	std::map<string, string> de_godot; // Node3D -> node3d.hpp
	{
		std::istringstream in(leer(casa / "godot-cpp/clases.txt"));
		string n, h;
		while (in >> n >> h) {
			de_godot[n] = h;
		}
	}

	std::multimap<string, string> devuelven; // create_timer -> scene_tree_timer.hpp
	{
		std::istringstream in(leer(casa / "godot-cpp/metodos.txt"));
		string m, h;
		while (in >> m >> h) {
			devuelven.emplace(m, h);
		}
	}

	vector<Fuente> F;
	vector<Clase> cand, clases;
	std::set<string> tipos; // clases y structs del juego, hereden de lo que hereden
	for (auto &p : fuentes(dir)) {
		string txt = leer(p);
		if (!txt.compare(0, 3, "\xEF\xBB\xBF")) { // BOM: solo vale al principio, y ahí va el #line
			txt.erase(0, 3);
		}
		F.push_back({ fs::relative(p, juego), txt, {}, {} });
		F.back().lex();
		buscar(F.back(), F.size() - 1, 0, F.back().t.size(), "", cand, tipos);
	}

	// Son de Godot las que heredan de Godot o de otra que ya lo es. En ese orden: Godot
	// exige registrar la base antes que la derivada.
	std::map<string, size_t> mias;
	auto de_godot_es = [&](const Clase &c) {
		if (c.base_txt == c.base) { // sin calificar: si el juego tiene un tipo con ese nombre, es el suyo
			return de_godot.count(c.base) && !tipos.count(c.base);
		}
		return de_godot.count(c.base) && (c.base_txt == "godot::" + c.base || c.base_txt == "::godot::" + c.base);
	};
	for (bool cambio = true; cambio;) {
		cambio = false;
		for (auto &c : cand) {
			if (!c.nombre.empty() && (de_godot_es(c) || mias.count(c.base))) {
				if (!c.publica) {
					F[c.f].error(c.llave, "'" + c.nombre + "' tiene que heredar con public: class " + c.nombre + " : public " + c.base_txt);
				}
				if (mias.count(c.nombre) || de_godot.count(c.nombre)) {
					F[c.f].error(c.llave, "ya existe una clase '" + c.nombre + "': en Godot los nombres son globales");
				}
				mias[c.nombre] = c.f;
				clases.push_back(c);
				c.nombre.clear();
				cambio = true;
			}
		}
	}

	// Cada cabecera se registra en su propio .cpp: tocar una clase no recompila las demás, y lo
	// que declare un fichero (un `using namespace`, por ejemplo) no se cuela en los otros.
	std::map<size_t, string> bind, fun; // por fichero
	string decl, reg, crea, entra, libera;
	int globales = 0;
	std::set<string> cabeceras;
	std::map<size_t, vector<Edicion>> eds;
	for (auto &c : clases) {
		if (!ext(F[c.f].ruta, { ".hpp", ".h", ".hh", ".hxx" })) {
			if (c.manual) {
				continue; // GDExtension clásico en un .cpp: que se registre él
			}
			F[c.f].error(c.llave, "las clases de Godot van en un .hpp (los métodos pueden estar en el .cpp)");
		}
		if (!c.manual) {
			bind[c.f] += procesar(F[c.f], c, eds[c.f], utf8(juego / F[c.f].ruta)) + "\n";
		}
		// Los nombres de clase son únicos en todo el juego, así que estos también.
		auto funcion = [&](const string &que, const string &param, const string &cuerpo) {
			const string f = "void " + que + "_" + c.nombre + "(" + param + ")";
			decl += f + ";\n";
			fun[c.f] += f + " {\n\t" + cuerpo + "\n}\n";
			return que + "_" + c.nombre;
		};
		const string t = "<" + c.completo() + ">";
		reg += "\t\t" + funcion("register", "", "::gdt::internal::register_class<" + c.completo() + ", " + (c.tool ? "true" : "false") + ">();") + "();\n";
		if (c.global) {
			crea += "\t\t" + funcion("create", "", "::gdt::internal::global_create" + t + "();") + "();\n";
			entra += "\t\t\t" + funcion("enter_tree", "::godot::Node *root", "::gdt::internal::global_enter_tree" + t + "(root);") + "(root);\n";
			libera = "\t\t" + funcion("free", "", "::gdt::internal::global_free" + t + "();") + "();\n" + libera; // al revés: el primero vive más
			globales++;
		}
	}

	std::set<fs::path> escritos;
	auto poner = [&](const fs::path &p, const string &t) {
		escribir(p, t);
		escritos.insert(p.lexically_normal());
	};
	for (size_t i = 0; i < F.size(); i++) {
		for (size_t k = 0; k < F[i].t.size(); k++) {
			if (F[i].es(k, "[[")) { // [[Range(0, 1)]] no es la clase Range
				k = F[i].cierre(k);
			} else if (auto it = de_godot.find(F[i].t[k].s); it != de_godot.end()) {
				cabeceras.insert(it->second);
			} else if (F[i].es(k + 1, "(")) { // get_tree()->create_timer(1)->...: la clase no se nombra
				for (auto [m, fin] = devuelven.equal_range(F[i].t[k].s); m != fin; ++m) {
					cabeceras.insert(m->second);
				}
			}
		}
		string r;
		size_t pos = 0;
		auto &e = eds[i];
		std::sort(e.begin(), e.end(), [](auto &a, auto &b) { return a.a < b.a; });
		for (auto &x : e) {
			r += F[i].txt.substr(pos, x.a - pos) + x.s;
			pos = x.b;
		}
		r += F[i].txt.substr(pos);
		// Los errores del compilador apuntan a tu fichero, no a esta copia.
		string cab = "#line 1 \"" + utf8(juego / F[i].ruta) + "\"\n";
		poner(gen / "src" / F[i].ruta.lexically_relative(cfg.carpeta), (e.empty() ? "" : "#pragma once\n#include \"gdt_class.hpp\"\n") + cab + r);
	}

	const string aviso = "// Generated by gdt. Do not edit: it is overwritten on every build.\n";
	if (automatico) {
		string inc = aviso + "// Included before every file of yours. Turn it off with [cpp] auto_includes = false.\n#pragma once\n";
		for (auto &h : cabeceras) {
			inc += "#include <godot_cpp/classes/" + h + ">\n";
		}
		poner(gen / "common.hpp", inc + "#include \"gdt.hpp\"\n#include \"gdt_bind.hpp\"\n");
	}
	for (auto &[f, cuerpo] : fun) {
		// La tuya primero: con auto_includes = false, si le falta un include se ve aquí.
		const string h = utf8(F[f].ruta.lexically_relative(cfg.carpeta));
		poner(gen / "bind" / fs::path(F[f].ruta.lexically_relative(cfg.carpeta)).concat(".cpp"),
				aviso + "#include \"src/" + h + "\"\n#include \"gdt_bind.hpp\"\n\n" + bind[f] + "namespace gdt::generated {\n" + cuerpo + "} // namespace gdt::generated\n");
	}

	string r = aviso + "#include \"gdt_bind.hpp\"\n#include <godot_cpp/godot.hpp>\n\n// Defined in bind/, one file per header of yours.\nnamespace gdt::generated {\n" +
			decl + "} // namespace gdt::generated\nusing namespace gdt::generated;\n\n";
	if (globales) {
		r += R"(// Puts the [[Global]] nodes in the tree before the main scene. See globals_autoload().
class GDTGlobals : public ::godot::Node {
	GDCLASS(GDTGlobals, ::godot::Node)
	static void _bind_methods() {}

protected:
	void _notification(int p_what) {
		if (p_what == NOTIFICATION_PARENTED) { // when it enters the tree, /root is already busy
			::godot::Node *root = get_parent();
)" + entra + R"(		} else if (p_what == NOTIFICATION_READY) {
			queue_free();
		}
	}
};

)";
		reg += "\t\tGDREGISTER_RUNTIME_CLASS(GDTGlobals)\n";
		crea += "\t\t::gdt::internal::globals_autoload(\"res://gdt/globals.tscn\");\n";
		poner(sal / "globals.tscn", "[gd_scene format=3]\n\n[node name=\"GDTGlobals\" type=\"GDTGlobals\"]\n");
	} else {
		fs::remove(sal / "globals.tscn");
	}

	r += R"(extern "C" GDExtensionBool GDE_EXPORT gdt_entry(GDExtensionInterfaceGetProcAddress p_get_proc, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_init) {
	::godot::GDExtensionBinding::InitObject init(p_get_proc, p_library, r_init);
	init.register_initializer([](::godot::ModuleInitializationLevel p_level) {
		if (p_level != ::godot::MODULE_INITIALIZATION_LEVEL_SCENE) {
			return;
		}
)" + reg + crea + R"(	});
	init.register_terminator([](::godot::ModuleInitializationLevel) {});
)" + (globales ? "\tinit.register_shutdown_callback([]() {\n" + libera + "\t});\n" : string()) +
			R"(	init.set_minimum_library_initialization_level(::godot::MODULE_INITIALIZATION_LEVEL_SCENE);
	return init.init();
}
)";
	poner(gen / "register.cpp", r);
	poner(sal / "game.gdextension", EXTENSION);
	poner(sal / ".gitignore", "*\n");
	poner(gen / ".gdignore", "");

	// Godot la descubriría solo al abrir el proyecto, pero entonces aborta al cerrarse
	// (4.7, visto con --import). Si ya está en su lista, no.
	const fs::path lista = juego / ".godot/extension_list.cfg";
	string l = fs::exists(lista) ? leer(lista) : "";
	if (l.find("res://gdt/game.gdextension") == string::npos) {
		escribir(lista, l + (l.empty() || l.back() == '\n' ? "" : "\n") + "res://gdt/game.gdextension\n");
	}

	// Autocompletado: clangd (VS Code, CLion, Zed...) lee esto sin configurar nada.
	string cf = "-xc++\n-std=c++" + cfg.estandar + "\n-Wno-unknown-attributes\n";
	for (auto &d : { casa / "godot-cpp/include", casa / "godot-cpp/gen/include", casa, gen }) {
		cf += "-I" + utf8(fs::absolute(d)) + "\n";
	}
	for (auto &d : cfg.includes) {
		cf += "-I" + utf8(juego / d) + "\n";
	}
	for (auto &d : cfg.definiciones) {
		cf += "-D" + d + "\n";
	}
	escribir(dir / "compile_flags.txt", cf + (automatico ? "-include\ncommon.hpp\n" : ""));

	for (auto &p : fuentes(gen)) { // restos de ficheros que ya no existen
		if (!escritos.count(p.lexically_normal())) {
			fs::remove(p);
		}
	}
	std::cout << "gdt: " << clases.size() << (clases.size() == 1 ? " clase" : " clases") << " en " << F.size()
			  << (F.size() == 1 ? " fichero\n" : " ficheros\n");
}

// ─── Compilación ─────────────────────────────────────────────────────────────
static string q(const fs::path &p) { return "\"" + p.generic_string() + "\""; }

static void ejecutar(const string &c) {
	std::cout.flush();
#ifdef _WIN32
	int r = std::system(("\"" + c + "\"").c_str()); // cmd /c se come las comillas de fuera
#else
	int r = std::system(c.c_str());
#endif
	if (r != 0) {
		throw Error{ "falló: " + c };
	}
}

static string entorno(const char *n) {
	const char *v = std::getenv(n);
	return v ? v : "";
}

static string este_pc() {
#if defined(_WIN32) && (defined(_M_ARM64) || defined(__aarch64__))
	return "windows-arm64";
#elif defined(_WIN32)
	return "windows-x86_64";
#elif defined(__APPLE__)
	return "macos";
#elif defined(__aarch64__)
	return "linux-arm64";
#else
	return "linux-x86_64";
#endif
}

static string toolchain(const string &o) {
	auto necesita = [&](const char *v, const string &que) {
		if (entorno(v).empty()) {
			throw Error{ o + " necesita " + que + " y la variable " + v };
		}
		return entorno(v);
	};
	string r;
	if (o.rfind("android-", 0) == 0) {
		string ndk = entorno("ANDROID_NDK_ROOT");
		const string sdk = entorno("ANDROID_HOME").empty() ? entorno("ANDROID_SDK_ROOT") : entorno("ANDROID_HOME");
		if (ndk.empty() && !sdk.empty() && fs::is_directory(fs::path(sdk) / "ndk")) {
			for (auto &e : fs::directory_iterator(fs::path(sdk) / "ndk")) { // el más nuevo que haya
				ndk = std::max(ndk, e.path().generic_string());
			}
		}
		if (ndk.empty()) {
			throw Error{ o + " necesita el NDK de Android: define ANDROID_NDK_ROOT, o ANDROID_HOME si lo instalaste con Android Studio" };
		}
		static const std::map<string, string> ABI = { { "arm64", "arm64-v8a" }, { "arm32", "armeabi-v7a" }, { "x86_64", "x86_64" }, { "x86_32", "x86" } };
		auto it = ABI.find(o.substr(8));
		if (it == ABI.end()) {
			throw Error{ "no conozco " + o };
		}
		r = " -DCMAKE_TOOLCHAIN_FILE=" + q(fs::path(ndk) / "build/cmake/android.toolchain.cmake") +
				" -DANDROID_ABI=" + it->second + " -DANDROID_PLATFORM=android-24 -DANDROID_STL=c++_static";
	} else if (o == "web") {
		r = " -DCMAKE_TOOLCHAIN_FILE=" + q(fs::path(necesita("EMSDK", "Emscripten")) / "upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake");
	} else if (o == "ios") {
		r = " -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0";
	} else if (o == "macos") {
		r = " \"-DCMAKE_OSX_ARCHITECTURES=x86_64;arm64\" -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0";
	} else if (o.rfind("windows-", 0) == 0 && este_pc().rfind("windows", 0) == 0) {
		return " -A " + string(o == "windows-arm64" ? "ARM64" : "x64"); // Visual Studio, sin Ninja
	} else if (o.rfind("windows-", 0) == 0) {
		const string pre = (o == "windows-arm64" ? "aarch64" : "x86_64") + string("-w64-mingw32-");
		r = " -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_CXX_COMPILER=" + pre + "g++ -DCMAKE_C_COMPILER=" + pre + "gcc -DCMAKE_RC_COMPILER=" + pre + "windres";
	} else if (o == "linux-arm64" || o == "linux-x86_64") {
		if (o != este_pc() && entorno("CXX").empty()) {
			throw Error{ o + " necesita un compilador cruzado en las variables CC y CXX" };
		}
		if (o != este_pc()) {
			r = " -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=" + string(o == "linux-arm64" ? "aarch64" : "x86_64");
		}
	} else {
		throw Error{ "no conozco el objetivo '" + o +
			"'. Hay: linux-x86_64, linux-arm64, windows-x86_64, windows-arm64, macos, web, ios, android (o una sola: android-arm64, android-arm32, android-x86_64, android-x86_32)" };
	}
	static const bool ninja = std::system(
#ifdef _WIN32
									  "ninja --version >NUL 2>&1"
#else
									  "ninja --version >/dev/null 2>&1"
#endif
									  ) == 0;
	return (ninja ? " -G Ninja" : "") + r;
}

// Los miembros públicos que el compilador no ha podido exponer. Los deja escritos dentro de la
// librería de debug (GDT_NOTE en gdt.hpp): es la única forma igual en todos los compiladores.
static void no_expuestos(const fs::path &juego, const fs::path &libreria) {
	const string lib = leer(libreria), marca = "GDT_NOTE|";
	size_t ancho = 0;
	vector<std::array<string, 3>> v;
	for (size_t i = lib.find(marca); i != string::npos; i = lib.find(marca, i + 1)) {
		const string n = lib.substr(i + marca.size(), lib.find('\0', i) - i - marca.size());
		const size_t a = n.find('|'), b = n.find('|', a + 1);
		if (a == string::npos || b == string::npos) {
			continue;
		}
		v.push_back({ n.substr(0, a), n.substr(a + 1, b - a - 1), n.substr(b + 1) });
	}
	auto clave = [](const string &d) { // "cpp/x.hpp:12" -> por número, no por texto
		const size_t p = d.rfind(':');
		return std::make_pair(d.substr(0, p), std::atoi(d.c_str() + p + 1));
	};
	std::sort(v.begin(), v.end(), [&](auto &x, auto &y) { return std::make_pair(clave(x[0]), x[1]) < std::make_pair(clave(y[0]), y[1]); });
	v.erase(std::unique(v.begin(), v.end()), v.end());
	for (auto &n : v) {
		ancho = std::max(ancho, n[0].size() + n[1].size());
	}
	string t = "# Public members that Godot cannot see. They work normally in C++.\n"
			   "# If it is on purpose, mark it [[Hidden]] and it will leave this list.\n\n";
	for (auto &n : v) {
		t += n[0] + "  " + n[1] + string(ancho - n[0].size() - n[1].size(), ' ') + "  " + n[2] + "\n";
	}
	escribir(juego / "gdt/not_exposed.txt", t + (v.empty() ? "None: everything public is exposed.\n" : ""));
	if (!v.empty()) {
		std::cout << "gdt: " << v.size() << (v.size() == 1 ? " miembro público" : " miembros públicos") << " sin exponer a Godot: gdt/not_exposed.txt\n";
	}
}

static void compilar(const fs::path &juego, const Config &cfg, const string &obj, const string &tipo) {
	if (tipo != "debug" && tipo != "release") {
		throw Error{ "el tipo es debug o release, no '" + tipo + "'" };
	}
	const string base = " -DGDT_TIPO=" + tipo + " -DGDT_OBJETIVO=" + obj + " -DCMAKE_BUILD_TYPE=Release" + toolchain(obj);
	const unsigned nj = std::max(1u, std::thread::hardware_concurrency());
	auto cmake = [&](const fs::path &src, const fs::path &out, const string &extra) {
		// La configuración se guarda: solo se repite si cambia algo.
		const string orden = "cmake -S " + q(src) + " -B " + q(out) + base + extra + " -Wno-dev";
		const fs::path marca = out / "gdt-orden.txt";
		if (!fs::exists(marca) || leer(marca) != orden) {
			fs::remove_all(out);
#ifdef _WIN32
			ejecutar(orden + " >NUL");
#else
			ejecutar(orden + " >/dev/null");
#endif
			escribir(marca, orden);
		}
		ejecutar("cmake --build " + q(out) + " --config Release --parallel " + std::to_string(nj) + (este_pc().rfind("windows", 0) ? "" : " -- -nologo -v:q"));
	};

	// godot-cpp se compila una vez por objetivo y lo comparten todos tus juegos.
	const fs::path cache = entorno("GDT_CACHE").empty() ? casa / ".cache" : fs::path(entorno("GDT_CACHE"));
	const fs::path cpp = cache / (obj + "-" + tipo);
	// Con qué se compiló: tras un `gdt update` que traiga otro godot-cpp hay que rehacerlo.
	const string clave = leer(casa / "godot-cpp/VERSION") + leer(casa / "comun.cmake") + leer(casa / "godot-cpp/CMakeLists.txt") + base + entorno("CXX");
	if (!fs::exists(cpp / "listo") || leer(cpp / "listo") != clave) {
		fs::remove(cpp / "gdt-orden.txt"); // desde cero
		std::cout << "gdt: compilando godot-cpp para " << obj << " (" << tipo << "). Solo la primera vez, unos minutos.\n";
		cmake(casa / "godot-cpp", cpp, "");
		escribir(cpp / "listo", clave);
	}

	string defs, incs;
	for (auto &d : cfg.definiciones) {
		defs += (defs.empty() ? "" : ";") + d;
	}
	for (auto &d : cfg.includes) {
		incs += (incs.empty() ? "" : ";") + (juego / d).generic_string();
	}
	cmake(casa, juego / "gdt" / "obj" / (obj + "-" + tipo),
			" -DGDT_JUEGO=" + q(juego) + " -DGDT_FUENTES=" + q(juego / cfg.carpeta) + " -DGDT_CPP=" + q(cpp) + " -DGDT_STD=" + cfg.estandar + " -DGDT_AUTO=" + (cfg.auto_includes == "false" ? "OFF" : "ON") + " \"-DGDT_DEFS=" + defs + "\" \"-DGDT_INCS=" + incs + "\"");
	escribir(juego / "gdt" / "obj" / ".gdignore", "");
	if (tipo == "debug") {
		for (auto &e : fs::directory_iterator(juego / "gdt/bin")) {
			if (e.is_regular_file() && e.path().stem() == "game." + obj + ".debug" && !ext(e.path(), { ".pdb", ".lib", ".exp" })) {
				no_expuestos(juego, e.path());
			}
		}
	}
	std::cout << "gdt: listo, " << obj << " " << tipo << "\n";
}

static void vigilar(const fs::path &juego) {
	auto huella = [&] {
		string h;
		std::error_code ec;
		auto anotar = [&](const fs::path &p) {
			h += p.string() + std::to_string(static_cast<long long>(fs::last_write_time(p, ec).time_since_epoch().count()));
		};
		anotar(juego / "game.toml");
		for (auto &p : fuentes(juego / leer_config(juego).carpeta)) {
			anotar(p);
		}
		return h;
	};
	std::cout << "gdt: vigilando. Guarda un fichero y vuelve a la ventana de Godot. Ctrl+C para salir.\n";
	string antes, ultimo;
	int fallos = 0;
	auto avisar = [&](const string &m) { // una vez, no cinco por segundo
		if (m != ultimo) {
			std::cerr << m << "\n";
		}
		ultimo = m;
	};
	for (;; std::this_thread::sleep_for(std::chrono::milliseconds(200))) {
		try {
			string h = huella();
			if (h == antes) {
				continue;
			}
			antes = h;
			ultimo.clear();
			auto t0 = std::chrono::steady_clock::now();
			Config c = leer_config(juego);
			generar(juego, c);
			compilar(juego, c, este_pc(), "debug");
			std::cout << "gdt: " << std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() << " s\n";
		} catch (const Error &e) {
			avisar(e.msg); // se sigue vigilando: lo normal es estar a medias
		} catch (const fs::filesystem_error &e) { // el editor de texto puede estar guardando
			if (++fallos > 5) { // más de un segundo seguido: no es eso
				avisar(string("gdt: ") + e.what());
			}
			antes.clear(); // que lo reintente aunque no cambie nada más
			continue;
		}
		fallos = 0;
	}
}

// ─── Versión de los workflows: new, update, eject ────────────────────────────
// Un juego usa los workflows de godot_template de una de estas dos formas:
//   fijado    sus .yml los llaman con `uses: .../export.yml@<commit>`
//   ejectado  los lleva copiados, y .github/gdt.lock dice de qué commit salieron
static fs::path repo_gdt() { return casa.parent_path().parent_path(); }

static string salida(const string &c) {
#ifdef _WIN32
	FILE *p = _popen(("\"" + c + "\"").c_str(), "rb");
#else
	FILE *p = popen(c.c_str(), "r");
#endif
	if (!p) {
		throw Error{ "no se pudo ejecutar: " + c };
	}
	string r;
	char b[4096];
	for (size_t n; (n = fread(b, 1, sizeof b, p)) > 0;) {
		r.append(b, n);
	}
#ifdef _WIN32
	int e = _pclose(p);
#else
	int e = pclose(p);
#endif
	if (e != 0) {
		throw Error{ "falló: " + c };
	}
	while (!r.empty() && (r.back() == '\n' || r.back() == '\r')) {
		r.pop_back();
	}
	return r;
}
static string git(const string &c) { return salida("git -C " + q(repo_gdt()) + " " + c); }

// Va a una línea de comandos y a un .yml.
static void validar_ref(const string &r) {
	if (r.empty() || r[0] == '-' || r.find("..") != string::npos ||
			r.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._/-") != string::npos) {
		throw Error{ "'" + r + "' no es una rama ni un commit válidos" };
	}
}

static string traer(const string &ref) {
	validar_ref(ref);
	git("fetch -q origin " + ref);
	return git("rev-parse FETCH_HEAD");
}

// Los ficheros de un commit, sin tocar tu copia de godot_template.
struct Version {
	fs::path dir;
	explicit Version(const string &sha) {
		validar_ref(sha);
		dir = fs::temp_directory_path() / ("gdt-" + sha.substr(0, 12) + "-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
		git("worktree add -q --detach " + q(dir) + " " + sha);
	}
	~Version() {
		try {
			git("worktree remove --force " + q(dir));
		} catch (const Error &) { // es temporal: que se quede no rompe nada
		}
	}
	Version(const Version &) = delete;

	// Lo que se lleva un juego ejectado: todo lo que usan los workflows.
	std::set<string> ficheros() const {
		std::set<string> r;
		for (const char *raiz : { ".github", "tools", "_ci" }) {
			if (!fs::exists(dir / raiz)) {
				continue;
			}
			for (auto &e : fs::recursive_directory_iterator(dir / raiz)) {
				string p = e.path().lexically_relative(dir).generic_string();
				if (e.is_regular_file() && p.rfind("tools/gdt/pruebas/", 0) != 0) {
					r.insert(p);
				}
			}
		}
		return r;
	}
};

static string sin_cr(string s) { // git en Windows puede cambiar los finales de línea
	s.erase(std::remove(s.begin(), s.end(), '\r'), s.end());
	return s;
}
static bool iguales(const fs::path &a, const fs::path &b) {
	return fs::exists(a) && fs::exists(b) && sin_cr(leer(a)) == sin_cr(leer(b));
}
static void copiar(const fs::path &a, const fs::path &b) {
	fs::create_directories(b.parent_path());
	fs::copy_file(a, b, fs::copy_options::overwrite_existing);
}

static const std::regex USES(R"((uses:[ \t]*[\w.-]+/godot_template/\.github/workflows/[\w.-]+@)([\w./-]+)([ \t]*#[^\r\n]*)?)");

static vector<fs::path> workflows(const fs::path &juego) {
	vector<fs::path> v;
	if (fs::is_directory(juego / ".github/workflows")) {
		for (auto &e : fs::directory_iterator(juego / ".github/workflows")) {
			if (ext(e.path(), { ".yml", ".yaml" })) {
				v.push_back(e.path());
			}
		}
	}
	return v;
}

// Fija los `uses:` a un commit. Devuelve el que había antes; "" si no hay ninguno.
static string fijar(const fs::path &juego, const string &sha) {
	string antes;
	for (auto &p : workflows(juego)) {
		string t = leer(p);
		std::smatch m;
		if (std::regex_search(t, m, USES)) {
			antes = m[2];
			escribir(p, std::regex_replace(t, USES, "$01" + sha /* $1 + "24..." sería $12 */ + "  # " + git("log -1 --format=%cs " + sha)));
		}
	}
	return antes;
}

static fs::path lock(const fs::path &juego) { return juego / ".github/gdt.lock"; }

static void escribir_lock(const fs::path &juego, const string &sha) {
	escribir(lock(juego), "# Commit de godot_template del que salen los workflows. Lo usa `gdt update`.\n" + sha + "\n");
}
static string leer_lock(const fs::path &juego) {
	std::istringstream in(leer(lock(juego)));
	string l;
	while (std::getline(in, l)) {
		l = sin_cr(l);
		if (!l.empty() && l[0] != '#') {
			validar_ref(l);
			return l;
		}
	}
	throw Error{ ".github/gdt.lock no dice de qué commit salen los workflows" };
}

static void novedades(const string &antes, const string &sha) {
	try {
		validar_ref(antes);
		const string l = git("log --no-merges --format=\"  %s\" -20 " + antes + ".." + sha);
		std::cout << (l.empty() ? "" : l + "\n");
	} catch (const Error &) { // venía de una rama, o de un commit que ya no existe
	}
}

static void actualizar_herramienta(const string &sha) {
	// El C++ se compila aquí con esta copia y en la CI con la fijada: que sean la misma.
	const string fuente = leer(casa / "gdt.cpp");
	try {
		if (git("rev-parse HEAD") != sha) {
			git("merge -q --ff-only " + sha);
		}
	} catch (const Error &) {
		std::cout << "gdt: aviso: no he podido actualizar " << repo_gdt().generic_string() << " (¿otra rama o cambios sin guardar?).\n"
				  << "     Tu PC y la CI compilarán el C++ con versiones distintas.\n";
		return;
	}
	if (leer(casa / "gdt.cpp") != fuente) {
		std::cout << "gdt: hay una versión nueva de gdt. Recompílala como cuando la instalaste (docs/gdt.md).\n";
	}
}

static void actualizar(const fs::path &juego, const string &ref) {
	const bool ejectado = fs::exists(lock(juego));
	const string sha = traer(ref);

	if (!ejectado) {
		const string antes = fijar(juego, sha);
		if (antes.empty()) {
			throw Error{ "este juego no usa los workflows de godot_template: no hay ningún `uses:` en .github/workflows" };
		}
		std::cout << (antes == sha ? "gdt: ya estaba en la última versión, " : "gdt: workflows fijados a ") << sha.substr(0, 7) << "\n";
		if (antes != sha) {
			novedades(antes, sha);
		}
		actualizar_herramienta(sha);
		return;
	}

	const string antes = leer_lock(juego);
	if (antes == sha) {
		std::cout << "gdt: ya estaba en la última versión, " << sha.substr(0, 7) << "\n";
		return;
	}
	try {
		git("cat-file -e " + antes);
	} catch (const Error &) {
		git("fetch -q origin " + antes);
	}
	Version vieja(antes), nueva(sha);
	std::set<string> todos = vieja.ficheros();
	todos.merge(nueva.ficheros());
	int cambiados = 0;
	vector<string> tuyos;
	for (auto &f : todos) {
		const fs::path v = vieja.dir / f, n = nueva.dir / f, m = juego / f;
		if (iguales(v, n) || iguales(m, n)) {
			continue; // aquí no ha cambiado, o ya lo tienes
		}
		const bool intacto = fs::exists(v) ? iguales(m, v) : !fs::exists(m);
		if (!intacto) {
			if (fs::exists(m) || fs::exists(n)) {
				tuyos.push_back(f);
			}
		} else if (fs::exists(n)) {
			copiar(n, m);
			cambiados++;
		} else {
			fs::remove(m);
			cambiados++;
		}
	}
	escribir_lock(juego, sha);
	std::cout << "gdt: " << antes.substr(0, 7) << " -> " << sha.substr(0, 7) << ", " << cambiados << " ficheros actualizados\n";
	novedades(antes, sha);
	if (!tuyos.empty()) {
		std::cout << "gdt: estos los has cambiado tú y también han cambiado aquí. NO los he tocado:\n";
		for (auto &f : tuyos) {
			std::cout << "  " << f << "\n     git -C " << q(repo_gdt()) << " diff " << antes.substr(0, 12) << " " << sha.substr(0, 12) << " -- " << f << "\n";
		}
	}
	actualizar_herramienta(sha);
}

static void ejectar(const fs::path &juego) {
	if (fs::exists(lock(juego))) {
		throw Error{ "este juego ya tiene los workflows copiados" };
	}
	vector<fs::path> llaman;
	string sha;
	for (auto &p : workflows(juego)) {
		const string t = leer(p);
		std::smatch m;
		if (std::regex_search(t, m, USES)) {
			llaman.push_back(p);
			sha = m[2];
		}
	}
	if (llaman.empty()) {
		throw Error{ "este juego no usa los workflows de godot_template" };
	}
	sha = traer(sha); // la versión que ya usas, no la última: ejectar no cambia nada
	Version v(sha);
	const auto fich = v.ficheros();
	for (auto &f : fich) {
		const fs::path d = juego / f;
		if (fs::exists(d) && !iguales(d, v.dir / f) && std::find(llaman.begin(), llaman.end(), d) == llaman.end()) {
			throw Error{ "ya existe " + f + " y es distinto: muévelo antes de seguir. No he tocado nada" };
		}
	}
	for (auto &p : llaman) {
		fs::remove(p); // los sustituyen los completos
	}
	for (auto &f : fich) {
		copiar(v.dir / f, juego / f);
	}
	escribir_lock(juego, sha);
	std::cout << "gdt: " << fich.size() << " ficheros copiados (" << sha.substr(0, 7) << "). Los workflows ya son tuyos:\n"
			  << "     cambia lo que quieras, y `gdt update` seguirá actualizando lo que no toques.\n";
}

static void nuevo(const fs::path &dst) {
	const fs::path repo = repo_gdt();
	if (fs::exists(dst) && !fs::is_empty(dst)) {
		throw Error{ dst.string() + " ya existe y no está vacía" };
	}
	fs::create_directories(dst);
	fs::copy(repo / "plantilla", dst, fs::copy_options::recursive);
	fs::remove(dst / ".gdignore");
	for (const char *f : { "game.toml", "export_presets.cfg", "icon.svg" }) {
		fs::copy_file(repo / f, dst / f, fs::copy_options::overwrite_existing);
	}
	string sha;
	try {
		sha = traer("main");
	} catch (const Error &) { // sin red
		sha = git("rev-parse origin/main");
	}
	fijar(dst, sha);
	std::cout << "gdt: juego creado en " << dst.string() << "\n     cd " << dst.string() << " && gdt build, y ábrelo con Godot\n";
}

int main(int argc, char **argv) {
	vector<string> a(argv + 1, argv + argc);
	try {
		if (!entorno("GDT_HOME").empty()) {
			casa = entorno("GDT_HOME");
		} else {
			std::error_code ec;
#ifdef __linux__
			casa = fs::read_symlink("/proc/self/exe", ec).parent_path();
#else
			casa = fs::weakly_canonical(fs::absolute(argv[0]), ec).parent_path();
#endif
			if (!fs::exists(casa / "godot-cpp")) {
				casa = GDT_CASA;
			}
		}
		if (!fs::exists(casa / "godot-cpp/clases.txt")) {
			throw Error{ "no encuentro tools/gdt. Define GDT_HOME con su ruta" };
		}
		const fs::path juego = fs::current_path();
		const string orden = a.empty() ? "" : a[0];
		if (orden == "gen") {
			generar(juego, leer_config(juego));
		} else if (orden == "build") {
			string tipo = "debug", obj = este_pc();
			for (size_t i = 1; i < a.size(); i++) {
				(a[i] == "debug" || a[i] == "release" ? tipo : obj) = a[i];
			}
			Config c = leer_config(juego);
			generar(juego, c);
			if (obj == "android") {
				for (const char *a : { "arm64", "arm32", "x86_64", "x86_32" }) {
					compilar(juego, c, string("android-") + a, tipo);
				}
			} else {
				compilar(juego, c, obj, tipo);
			}
		} else if (orden == "watch") {
			vigilar(juego);
		} else if (orden == "new" && a.size() == 2) {
			nuevo(a[1]);
		} else if (orden == "update" && a.size() <= 2) {
			actualizar(juego, a.size() == 2 ? a[1] : "main");
		} else if (orden == "eject" && a.size() == 1) {
			ejectar(juego);
		} else {
			std::cout << "gdt new <carpeta>                      crea un juego\n"
						 "gdt build [objetivo] [debug|release]   compila el C++. Objetivos: web, android, ios, macos,\n"
						 "                                       windows-x86_64, linux-arm64... Sin él, este PC\n"
						 "gdt watch                              recompila al guardar\n"
						 "gdt update [rama|commit]               actualiza los workflows del juego\n"
						 "gdt eject                              los copia dentro, para personalizarlos\n";
			return orden.empty() || orden == "help" || orden == "--help" ? 0 : 2;
		}
	} catch (const Error &e) {
		std::cerr << e.msg << "\n";
		return 1;
	} catch (const std::exception &e) {
		std::cerr << "gdt: " << e.what() << "\n";
		return 1;
	}
}
