// gdt — la herramienta de godot_template.
//
//   gdt new <carpeta>                      crea un juego
//   gdt build [objetivo] [debug|release]   compila el C++ (por defecto: este PC, debug)
//   gdt watch                              recompila al guardar; el editor recarga solo
//   gdt analyze                            pasa cppcheck y clang-tidy a tu C++, si los tienes
//   gdt update [rama|commit]               pone los workflows del juego a la última versión
//   gdt eject                              copia los workflows dentro, para personalizarlos
//   gdt gen                                solo transpila
//
// Se ejecuta en la raíz del juego. Compilarlo:  c++ ruta/gdt.cpp -o gdt   (en macOS, c++ -std=c++17)
//
// REGLA DE DISEÑO DEL TRANSPILADOR: el C++ del juego llega TAL CUAL al compilador. gdt solo mira las clases
// que heredan de una de Godot, y ahí hace dos cosas: insertar GDT_CLASS(...) tras la '{' y
// poner cuerpo a las [[Signal]]. Los nombres de los miembros públicos van a register.cpp,
// y es el compilador quien decide cuáles se pueden exponer (ver gdt_bind.hpp). Ante la duda, no
// tocar: un miembro sin exponer se ve enseguida; un C++ mal reescrito, no.
//
// Y ESTÁ CONGELADO: cada línea de más es un sitio donde fallar. Un arreglo que lo haga crecer tiene
// que valer la pena; si se puede resolver con plantillas en gdt_bind.hpp, mejor ahí. Los tres
// apartados (Lexer, Clases, Miembros) no llegan a 600 líneas: que siga así.

#if __cplusplus < 201703L && !defined(_MSC_VER)
#error "Hace falta C++17. El compilador de Apple no lo usa por defecto: c++ -std=c++17 ruta/gdt.cpp -o gdt"
#endif

#include <algorithm>
#include <array>
#include <atomic>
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
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

namespace fs = std::filesystem;
using std::string;
using std::vector;

// isalpha() y compañía exigen un valor sin signo.
static unsigned char byte(char c) { return static_cast<unsigned char>(c); }

struct Error : std::runtime_error {
	using std::runtime_error::runtime_error;
};

static string read_file(const fs::path &p) {
	std::ifstream const f(p, std::ios::binary);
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
static void write_file(const fs::path &p, const string &t) {
	if (fs::exists(p) && read_file(p) == t) {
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
struct Token {
	string s;
	size_t a, b;
	int line;
	bool ident() const { return isalpha(byte(s[0])) || s[0] == '_' || byte(s[0]) >= 0x80; }
};

static const std::set<string> KEYWORDS = { "alignas", "alignof", "asm", "auto", "bool", "char", "char8_t", "char16_t", "char32_t", "class",
	"concept", "const", "consteval", "constexpr", "constinit", "decltype", "default", "delete", "double", "enum", "explicit", "extern", "false",
	"final", "float", "friend", "inline", "int", "long", "mutable", "namespace", "noexcept", "nullptr", "operator", "override", "private", "protected",
	"public", "requires", "short", "signed", "sizeof", "static", "static_assert", "struct", "template", "this", "thread_local", "true", "typedef",
	"typename", "union", "unsigned", "using", "virtual", "void", "volatile", "wchar_t" };

// De dos caracteres solo los que confundirían: el '<' de <= y de << no abre una plantilla.
static const std::set<string> OPERATORS = { "[[", "::", "->", "<=", ">=", "==", "!=", "<<" };

struct Source {
	fs::path path; // relativa al juego
	string text;
	vector<Token> t;

	[[noreturn]] void error(size_t i, const string &m) const {
		throw Error{ path.generic_string() + ":" + std::to_string(i < t.size() ? t[i].line : 1) + ": error: " + m };
	}

	void lex() {
		size_t i = 0, n = text.size();
		int l = 1;
		auto advance = [&](size_t until) {
			for (until = std::min(until, n); i < until; i++) {
				l += text[i] == '\n';
			}
		};
		auto push_token = [&](size_t end) {
			end = std::min(end, n);
			t.push_back({ text.substr(i, end - i), i, end, l });
			advance(end);
		};
		// Los bytes >= 0x80 son UTF-8: `tamaño` es un identificador válido.
		auto is_word = [&](char c) { return isalnum(byte(c)) || c == '_' || byte(c) >= 0x80; };
		// Cuánto ocupa un '\\' que une esta línea con la siguiente; 0 si no lo es.
		auto line_splice = [&](size_t j) -> size_t {
			return text[j] != '\\' ? 0 : !text.compare(j, 2, "\\\n") ? 2 : !text.compare(j, 3, "\\\r\n") ? 3 : 0;
		};
		auto string_end = [&](size_t j) { // j está en la comilla que abre
			size_t e = j + 1;
			while (e < n && text[e] != text[j] && text[e] != '\n') {
				e += text[e] == '\\' ? std::max<size_t>(2, line_splice(e)) : 1;
			}
			return e < n && text[e] == text[j] ? e + 1 : std::min(e, n);
		};
		struct Directive {
			string name, rest;
			size_t push_token; // cuántos tokens había antes
		};
		vector<Directive> dirs;
		bool line_start = true; // ¿solo espacios desde el principio de la línea?
		while (i < n) {
			char const c = text[i];
			if (c == '\n') {
				line_start = true;
				advance(i + 1);
				continue;
			}
			if (isspace(byte(c))) {
				i++;
				continue;
			}
			if (!text.compare(i, 2, "//")) {
				while (i < n && text[i] != '\n') {
					advance(i + std::max<size_t>(1, line_splice(i)));
				}
				continue;
			}
			if (!text.compare(i, 2, "/*")) {
				size_t const e = text.find("*/", i + 2);
				advance(e == string::npos ? n : e + 2);
				continue;
			}
			if (c == '#' && line_start) {
				const size_t from = i;
				while (i < n && text[i] != '\n' && text.compare(i, 2, "//")) {
					if (!text.compare(i, 2, "/*")) {
						const size_t e = text.find("*/", i + 2);
						advance(e == string::npos ? n : e + 2);
					} else if (text[i] == '"') { // #define URL "http://..." no abre un comentario
						advance(string_end(i));
					} else {
						advance(i + std::max<size_t>(1, line_splice(i)));
					}
				}
				std::istringstream d(text.substr(from + 1, i - from - 1));
				Directive x{ "", "", t.size() };
				d >> x.name >> x.rest;
				dirs.push_back(x);
				continue;
			}
			line_start = false;
			if (c == '"' || c == '\'') {
				push_token(string_end(i));
			} else if (is_word(c)) {
				size_t e = i;
				bool const is_number = isdigit(byte(c));
				while (e < n && (is_word(text[e]) || (is_number && (text[e] == '.' || (text[e] == '\'' && e + 1 < n && is_word(text[e + 1])))))) {
					e++;
				}
				const string prefix = text.substr(i, e - i);
				if (e < n && text[e] == '"' && (prefix == "R" || prefix == "LR" || prefix == "uR" || prefix == "UR" || prefix == "u8R")) { // R"delim( ... )delim"
					size_t const p = text.find('(', e);
					size_t const f = p == string::npos ? p : text.find(")" + text.substr(e + 1, p - e - 1) + "\"", p);
					push_token(f == string::npos ? n : f + (p - e - 1) + 2);
				} else {
					push_token(e);
				}
			} else if (OPERATORS.count(text.substr(i, 2))) {
				push_token(i + 2);
			} else {
				push_token(i + 1);
			}
		}

		// #if / #else: gdt no sabe qué rama se compilará. Si las llaves cuadran dentro de cada
		// una se miran todas (el compilador descarta lo que no exista). Si no, solo la primera. Lo que está en un `#if 0` nunca.
		struct Group {
			vector<size_t> cuts; // dónde empieza cada rama
			bool is_zero;
		};
		vector<Group> stack;
		vector<bool> skipped(t.size() + 1, false);
		for (auto &d : dirs) {
			if (!d.name.compare(0, 2, "if")) {
				stack.push_back({ { d.push_token }, d.name == "if" && d.rest == "0" });
			} else if (stack.empty()) {
				continue;
			} else if (!d.name.compare(0, 2, "el")) {
				stack.back().cuts.push_back(d.push_token);
			} else if (d.name == "endif") {
				Group g = stack.back();
				stack.pop_back();
				g.cuts.push_back(d.push_token);
				bool balanced = true;
				for (size_t b = g.is_zero ? 1 : 0; b + 1 < g.cuts.size(); b++) {
					int braces = 0;
					for (size_t k = g.cuts[b]; k < g.cuts[b + 1]; k++) {
						braces += skipped[k] ? 0 : t[k].s == "{" ? 1 : t[k].s == "}" ? -1 : 0;
						balanced = balanced && braces >= 0;
					}
					balanced = balanced && braces == 0;
				}
				bool used = false;
				for (size_t b = 0; b + 1 < g.cuts.size(); b++) {
					const bool drop = (g.is_zero && b == 0) || (!balanced && used);
					used = used || !drop;
					for (size_t k = g.cuts[b]; drop && k < g.cuts[b + 1]; k++) {
						skipped[k] = true;
					}
				}
			}
		}
		vector<Token> v;
		for (size_t k = 0; k < t.size(); k++) {
			if (!skipped[k]) {
				v.push_back(t[k]);
			}
		}
		t.swap(v);
	}

	// Vale con cualquier índice: fuera de rango no es nada.
	bool is(size_t i, const char *s) const { return i < t.size() && t[i].s == s; }
	bool is(size_t i, const std::set<string> &l) const { return i < t.size() && l.count(t[i].s); }
	bool ident(size_t i) const { return i < t.size() && t[i].ident() && !KEYWORDS.count(t[i].s); }
	bool is_access(size_t i) const { return (is(i, "public") || is(i, "private") || is(i, "protected")) && is(i + 1, ":"); }

	// i está en un abridor; devuelve su cierre, o t.size() si no lo tiene.
	size_t closing(size_t i) const {
		const string &opener = t[i].s, closer = opener == "{" ? "}" : opener == "(" ? ")" : opener == "<" ? ">" : "]";
		int d = 0;
		size_t last = t.size(); // en Ints<X < Y, 3> sobra un '<': vale el último '>'
		for (size_t k = i; k < t.size(); k++) {
			if (opener == "<" && (is(k, "(") || is(k, "{") || is(k, "["))) {
				k = closing(k);
			} else if (opener == "<" && (is(k, ";") || is(k, ")") || is(k, "}") || (is(k, "=") && !is(i - 1, "template")))) {
				break; // era un "menor que": ningún argumento de plantilla lleva un = suelto
			} else if (closer == "]") {
				d += is(k, "[[") ? 2 : is(k, "[") ? 1 : is(k, "]") ? -1 : 0;
			} else {
				d += is(k, opener.c_str()) ? 1 : is(k, closer.c_str()) ? -1 : 0;
				last = opener == "<" && is(k, ">") ? k : last;
			}
			if (d == 0) {
				return k;
			}
		}
		return last;
	}
	// El token que sigue a i, saltando entero lo que vaya entre (), {}, [] o <>.
	size_t next(size_t i) const {
		const bool less = is(i, "<") && i && (t[i - 1].ident());
		if (less || is(i, "(") || is(i, "{") || is(i, "[") || is(i, "[[")) {
			const size_t c = closing(i);
			return less && c == t.size() ? i + 1 : std::min(c + 1, t.size());
		}
		return i + 1;
	}
	// El texto de los tokens [a,b), en una línea y sin comentarios: acaba dentro de una macro.
	string text_of(size_t a, size_t b) const {
		string r;
		for (size_t k = a; k < b; k++) {
			r += (k > a && t[k].a != t[k - 1].b ? " " : "") + t[k].s;
		}
		return r;
	}
};

// ─── Clases ──────────────────────────────────────────────────────────────────
struct Edit {
	size_t a, b;
	string s;
};

struct Class {
	size_t f; // índice de fichero
	string name, ns, base, base_text;
	size_t brace, end;
	bool tool = false, global = false, manual = false; // manual: ya trae su GDCLASS
	bool is_struct = false, public_base = false;
	string qualified() const { return ns + name; }
};

using Attrs = std::map<string, string>;
static const std::set<string> ATTRIBUTES = { "Signal", "Tool", "Global", "Getter", "Setter", "Storage", "Hidden", "Group", "Subgroup",
	"Items", "Flags", "Range", "File", "Dir", "Multiline", "Password" };
// Para un literal que gdt escribe: godot-cpp lee los `const char *` como latin1, y rompería los acentos.
static string godot_name(const string &s) {
	const bool ascii = std::all_of(s.begin(), s.end(), [](char c) { return byte(c) < 0x80; });
	return "::godot::StringName(" + (ascii ? "\"" + s + "\"" : "::godot::String::utf8(\"" + s + "\")") + ")";
}

// El valor de un atributo, como un solo literal: 0, 10, "or_greater" -> "0, 10,or_greater".
static string with_quotes(const string &s) {
	string r = "\"";
	bool inside = false;
	size_t outside = 1; // desde dónde lo escrito en r está fuera de comillas
	for (size_t i = 0; i < s.size(); i++) {
		if (inside && s[i] == '\\' && i + 1 < s.size()) {
			r += s[i++];
			r += s[i];
		} else if (s[i] == '"') {
			while (!inside && r.size() > outside && string("uUL8 ").find(r.back()) != string::npos) {
				r.pop_back(); // el prefijo de U"..." y los espacios
			}
			inside = !inside;
			outside = r.size();
		} else {
			r += s[i];
		}
	}
	return r + "\"";
}

// Lee los [[...]] desde i y lo deja detrás. Los que no son de gdt se ignoran: son del compilador.
static Attrs parse_attributes(const Source &F, size_t &i) {
	Attrs r;
	while (F.is(i, "[[")) {
		size_t const end = F.closing(i);
		for (size_t k = i + 1; k + 1 < end; k++) {
			if (!F.t[k].ident() || F.is(k + 1, "::") || F.is(k - 1, "::")) {
				continue;
			}
			string n = F.t[k].s, arg;
			size_t const here = k;
			if (F.is(k + 1, "(")) {
				size_t const c = F.closing(k + 1);
				arg = F.text_of(k + 2, c);
				k = c;
			}
			if (ATTRIBUTES.count(n)) {
				r[n] = arg;
			} else if (isupper(byte(n[0]))) { // los estándar van en minúscula
				string l;
				for (const auto &a : ATTRIBUTES) {
					l += (l.empty() ? "" : ", ") + a;
				}
				F.error(here, "no existe el atributo [[" + n + "]]. Los de gdt son: " + l);
			}
		}
		i = std::min(end + 1, F.t.size());
	}
	return r;
}

// Recorre el ámbito de namespace y apunta las clases candidatas (con base).
static void find_classes(const Source &F, size_t f, size_t i, size_t end, const string &ns, vector<Class> &out, std::set<string> &type_names) {
	while (i < end) {
		if (F.is(i, "namespace") && !F.is(i ? i - 1 : 0, "using")) {
			size_t k = i + 1;
			string n;
			while (k < end && !F.is(k, "{") && !F.is(k, ";") && !F.is(k, "=")) {
				if (F.is(k, "[[")) {
					k = F.closing(k) + 1;
				} else {
					n += F.is(k, "inline") ? "" : F.t[k].s;
					k++;
				}
			}
			if (F.is(k, "{")) {
				size_t const c = F.closing(k);
				find_classes(F, f, k + 1, c, n.empty() ? ns : ns + n + "::", out, type_names);
				i = c + 1;
				continue;
			}
		}
		if (F.is(i, "extern") && i + 2 < end && F.is(i + 2, "{")) {
			i += 3; // extern "C" {  — su '}' suelto no molesta
			continue;
		}
		if ((F.is(i, "class") || F.is(i, "struct")) && !(i && (F.is(i - 1, "enum") || F.is(i - 1, ">") || F.is(i - 1, "friend") || F.is(i - 1, "<") || F.is(i - 1, ",")))) {
			size_t k = i + 1;
			Attrs const at = parse_attributes(F, k);
			size_t name_token = 0;
			while (k < end && F.t[k].ident()) { // class EXPORT(x) alignas(16) Nombre final
				if (F.is(k + 1, "(")) {
					k = F.closing(k + 1) + 1;
					continue;
				}
				name_token = F.is(k, "final") ? name_token : k;
				k++;
			}
			if (name_token && (F.is(k, ":") || F.is(k, "{"))) {
				type_names.insert(F.t[name_token].s);
			}
			if (name_token && F.is(k, ":")) {
				size_t b = k + 1;
				bool is_public = F.is(i, "struct");
				while (F.is(b, "public") || F.is(b, "private") || F.is(b, "protected") || F.is(b, "virtual")) {
					is_public = F.is(b, "public") || (is_public && F.is(b, "virtual"));
					b++;
				}
				size_t e = b;
				while (e < end && !F.is(e, "{") && !F.is(e, ",") && !F.is(e, ";")) {
					e = F.next(e); // la coma de Base<A, B> no separa bases
				}
				e = std::min(e, end);
				size_t open_brace = e;
				while (open_brace < end && !F.is(open_brace, "{") && !F.is(open_brace, ";")) {
					open_brace++;
				}
				if (F.is(open_brace, "{") && e > b) {
					Class c{ f, F.t[name_token].s, ns, F.t[e - 1].s, F.text_of(b, e), open_brace, F.closing(open_brace) };
					c.tool = at.count("Tool");
					c.global = at.count("Global");
					c.is_struct = F.is(i, "struct");
					c.public_base = is_public;
					for (size_t q = open_brace; q < c.end; q++) {
						c.manual |= F.is(q, "GDCLASS");
					}
					out.push_back(c);
					i = c.end + 1;
					continue;
				}
			}
		}
		i = F.is(i, "{") ? F.closing(i) + 1 : i + 1;
	}
}

// ─── Miembros ────────────────────────────────────────────────────────────────
static string property_info(const Source &F, size_t i, Attrs &at) {
	static const std::map<string, string> HINTS = { { "Items", "ENUM" }, { "Flags", "FLAGS" }, { "Range", "RANGE" }, { "File", "FILE" },
		{ "Dir", "DIR" }, { "Multiline", "MULTILINE_TEXT" }, { "Password", "PASSWORD" } };
	string hint = "PROPERTY_HINT_NONE", text = "\"\"";
	for (const auto &[a, h] : HINTS) {
		if (at.count(a)) {
			if (hint != "PROPERTY_HINT_NONE") {
				F.error(i, "una propiedad solo admite uno de estos: Items, Flags, Range, File, Dir, Multiline, Password");
			}
			hint = "PROPERTY_HINT_" + h;
			text = with_quotes(at[a]);
		}
	}
	for (const char *a : { "Items", "Flags", "Range", "Group", "Subgroup", "Getter", "Setter" }) {
		if (at.count(a) && at[a].empty()) {
			F.error(i, string("a [[") + a + "]] le falta el valor entre paréntesis");
		}
	}
	auto name = [&](const char *a) { return at.count(a) ? with_quotes(at[a]) : string("nullptr"); };
	return "{ ::godot::" + hint + ", " + text + ", ::godot::PROPERTY_USAGE_" + (at.count("Storage") ? "STORAGE" : "DEFAULT") + ", " +
			name("Setter") + ", " + name("Getter") + " }";
}

// Los parámetros de par..cpar: sus nombres ("" si no tienen) y sus valores por defecto.
static void parse_parameters(const Source &F, size_t open_paren, size_t close_paren, vector<string> &names, vector<string> &defaults) {
	for (size_t i = open_paren + 1; i < close_paren;) {
		size_t end = i, equals = 0;
		for (; end < close_paren && !F.is(end, ","); end = F.next(end)) {
			equals = !equals && F.is(end, "=") ? end : equals;
		}
		end = std::min(end, close_paren);
		if (end == i + 1 && F.is(i, "void")) {
			return;
		}
		const size_t u = (equals ? equals : end) - 1; // "int", "const String &" y "godot::Vector2" no tienen nombre
		names.push_back(u > i && F.ident(u) && !F.is(u - 1, "::") && !F.is(u - 1, "const") ? F.t[u].s : "");
		if (equals && F.is(equals + 1, "{")) {
			defaults.clear(); // {} no tiene tipo propio: ese argumento queda obligatorio
		} else if (equals) {
			const string v = F.text_of(equals + 1, end);
			defaults.push_back(v == "nullptr" ? "::godot::Variant()" : v);
		}
		i = end + 1;
	}
}

// Recorre los miembros de una clase. Anota en `ed` los cambios de tu fichero y devuelve _bind_methods.
static string process_class(const Source &F, const Class &c, vector<Edit> &edits, const string &abs_path) {
	static const std::set<string> OTHER_DECLS = { "using", "typedef", "static_assert" };
	static const std::set<string> TYPE_KEYS = { "enum", "struct", "class", "union" };
	static const std::set<string> TAKES_PARENS = { "decltype", "alignas", "explicit", "noexcept", "requires", "__attribute__", "__declspec" };
	static const std::set<string> CUTS = { "=", "{", "[", "[[", ",", ";", ":" };
	static const std::set<string> AFTER_PARENS = { ";", "{", ":", "=", "->", "&", "[[", "const", "volatile", "noexcept", "override", "final", "requires" };
	std::ostringstream o, props; // las propiedades, al final: su [[Setter]] puede ir después del campo
	const string C = c.qualified();
	bool in_public = c.is_struct;

	for (size_t k = c.brace + 1; k < c.end;) {
		if (F.is(k, ";") || F.is(k, "{")) { // un bloque suelto es lo que sobra de una declaración rara
			k = F.next(k);
			continue;
		}
		if (F.is_access(k)) {
			in_public = F.is(k, "public");
			k += 2;
			continue;
		}
		const size_t start = k;
		const string location = "\"" + utf8(F.path) + ":" + std::to_string(F.t[k].line) + "\""; // para gdt/not_exposed.txt
		const string pos = "#line " + std::to_string(F.t[k].line) + " \"" + abs_path + "\"\n"; // y para los errores
		Attrs at = parse_attributes(F, k);
		const bool is_template = F.is(k, "template"), is_friend = F.is(k, "friend"), hidden = at.count("Hidden");
		if (is_template) {
			k = F.next(k + 1);
		}

		// El primer '(' antes de un corte es el de un método. En "operator<(" el símbolo no abre nada.
		size_t p = k;
		bool is_operator = false;
		while (p < c.end && !F.is(p, "(") && !F.is(p, CUTS) && !F.is_access(p)) {
			is_operator = F.is(p, "operator");
			if (is_operator) {
				for (p += F.is(p + 1, "(") ? 3U : 1U; p < c.end && !F.is(p, "("); p++) {
				}
				break;
			}
			p = F.is(p, TAKES_PARENS) && F.is(p + 1, "(") ? F.next(p + 1) : F.next(p);
		}
		const size_t close_paren = F.is(p, "(") ? F.closing(p) : 0;

		if (F.is(k, OTHER_DECLS) || (is_friend && !close_paren)) {
			while (k < c.end && !F.is(k, ";")) {
				k = F.next(k);
			}
			continue;
		}

		if (F.is(k, TYPE_KEYS) && (!close_paren || p <= k + 2)) { // ¿solo un tipo, o también un campo? "enum { A } x;", "struct P p;"
			size_t e = k + 1, body = 0;
			bool names = false;
			for (; e < c.end && !F.is(e, ";"); e = F.next(e)) {
				const size_t after = F.is(e, "{") ? F.next(e) : 0;
				body = after && (F.ident(after) || F.is(after, "*")) ? after - 1 : body;
				names = names || (F.ident(e) && !F.is(e, "final") && (F.ident(e - 1) || F.is(e - 1, ">") || F.is(e - 1, "*")));
			}
			if (!body && (!names || (F.is(e - 1, "}") && !F.is(e - 2, "{")))) {
				k = e;
				continue;
			}
			k = std::max(k, body);
		}

		if (close_paren) {
			const string N = F.t[p - 1].s;
			const bool loose = p - 1 == k; // sin tipo delante: constructor o macro
			const bool is_dtor = F.is(p - 2, "~"), is_ctor = N == c.name && !is_dtor && !is_operator;
			if (close_paren < c.end && loose && !is_ctor && !F.is(close_paren + 1, AFTER_PARENS)) {
				k = close_paren + 1; // MACRO(x) sin ';'
				continue;
			}
			// Fin: ';' o el cuerpo. En "X() : a{1} { }" la primera llave es de un inicializador.
			size_t e = close_paren + 1, body = 0;
			for (bool inits = false; e < c.end && !F.is(e, ";") && !F.is_access(e); e = F.next(e)) {
				inits = inits || F.is(e, ":");
				if (F.is(e, "{") && !(inits && (F.t[e - 1].ident() || F.is(e - 1, ">")))) {
					body = e;
					e = F.closing(e);
					break;
				}
			}
			if (e >= c.end) {
				F.error(start, "esta declaración no termina: falta un ';', un ')' o una '}'");
			}
			k = F.is_access(e) ? e : e + 1;
			// "Error (*f)(int)" es un puntero a función.
			if (is_ctor || is_dtor || is_operator || is_friend || loose || !F.ident(p - 1) || F.is(p + 1, "*")) {
				continue;
			}

			vector<string> args, defaults;
			parse_parameters(F, p, close_paren, args, defaults);
			if (at.count("Signal")) {
				if (!F.is(p - 2, "void")) {
					F.error(p - 1, "la señal '" + N + "' tiene que devolver void");
				}
				string b = " { emit_signal(" + godot_name(N);
				for (auto &a : args) {
					if (a.empty()) {
						F.error(p - 1, "ponle nombre a todos los parámetros de la señal '" + N + "'");
					}
					b += ", " + a;
				}
				const Token &a = F.t[body ? body : e], &z = F.t[e];
				b += "); }";
				for (const char ch : F.text.substr(a.a, z.b - a.a)) {
					b += ch == '\n' ? "\n" : ""; // las mismas líneas que tenía
				}
				edits.push_back({ a.a, z.b, b });
			} else if (!in_public || N[0] == '_' || hidden) {
				continue;
			}
			string names = "{";
			for (size_t i = 0; i < args.size(); i++) {
				names += " \"" + (args[i].empty() ? "arg" + std::to_string(i) : args[i]) + "\",";
			}
			names += " }";
			if (at.count("Signal")) {
				o << pos << "\tGDT_SIGNAL(" << C << ", " << N << ", " << names << ")\n";
			} else if (is_template) {
				o << pos << "\tGDT_NOTE(" << C << ", " << N << ", " << location << ", \"it is a template\")\n";
			} else {
				o << pos << "\tGDT_METHOD(" << C << ", " << N << ", " << location << ", " << names;
				for (const auto &v : defaults) {
					o << ", " << v;
				}
				o << ")\n";
			}
			continue;
		}

		// Campo(s): "T a = 1, b{2}, c[3];" El nombre es lo que precede al primer corte de cada uno.
		if (at.count("Signal")) {
			F.error(start, "[[Signal]] va en un método: [[Signal]] void nombre(int valor);");
		}
		vector<string> fields;
		bool seen = false, is_static = false;
		size_t e = k;
		for (; e < c.end && !F.is_access(e); e = F.next(e)) {
			is_static = is_static || F.is(e, "static");
			if (!seen && e > k + 1 && F.is(e, CUTS)) {
				if (F.ident(e - 1)) {
					fields.push_back(F.t[e - 1].s);
				}
				seen = true;
			}
			if (F.is(e, ";")) {
				break;
			}
			seen = seen && !F.is(e, ",");
		}
		k = e; // si es un ';' lo salta la vuelta siguiente
		const bool has_attrs = !at.empty();
		if (hidden || !(has_attrs || (in_public && !is_static))) {
			continue;
		}
		for (const char *a : { "Getter", "Setter" }) {
			if (const string v = at.count(a) ? at[a] : ""; !v.empty()) {
				props << pos << "\tGDT_ACCESSOR(" << C << ", " << (v[0] == '"' ? v.substr(1, v.size() - 2) : v) << ")\n";
			}
		}
		for (const char *g : { "Group", "Subgroup" }) {
			if (at.count(g)) {
				props << "\t::gdt::internal::section(get_class_static(), " << (g[0] == 'S' ? "true" : "false") << ", " << with_quotes(at[g]) << ");\n";
			}
		}
		for (const auto &n : fields) {
			if (n[0] != '_' || has_attrs) { // como los métodos: _x es cosa tuya
				props << pos << "\tGDT_PROPERTY(" << C << ", " << n << ", " << location << ", " << (has_attrs ? "true" : "false") << ", " << property_info(F, start, at) << ")\n";
			}
		}
	}

	edits.push_back({ F.t[c.brace].b, F.t[c.brace].b, " GDT_CLASS(" + c.name + ", " + c.base_text + ")" + (c.is_struct ? " public:" : "") });
	return "void " + C + "::_bind_methods() {\n" + o.str() + props.str() + "}\n";
}

// ─── game.toml: solo la sección [cpp] ────────────────────────────────────────
// config.py es quien lo valida entero. Aquí basta con leer textos, números y listas.
struct Config {
	string folder = "cpp", standard = "20", enabled = "false", auto_includes = "true";
	vector<string> definitions, includes;
};

static Config read_config(const fs::path &game) {
	if (!fs::exists(game / "game.toml")) {
		throw Error{ "aquí no hay game.toml: ejecuta gdt en la raíz del juego" };
	}
	Config c;
	std::istringstream in(read_file(game / "game.toml"));
	string l, section;
	while (std::getline(in, l)) {
		auto trim = [](string s) { // quita el comentario, respetando las cadenas
			char q = 0;
			for (size_t i = 0; i < s.size(); i++) {
				if (q == '"' && s[i] == '\\') {
					i++; // \" no cierra
				} else if (q) {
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
		l = trim(l);
		if (l.empty()) {
			continue;
		}
		if (l[0] == '[') {
			section = l;
			continue;
		}
		size_t const eq = l.find('=');
		if (section != "[cpp]" || eq == string::npos) {
			continue;
		}
		string k = trim(l.substr(0, eq)), v = trim(l.substr(eq + 1));
		while (v[0] == '[' && v.back() != ']' && std::getline(in, l)) {
			v += trim(l);
		}
		vector<string> strings;
		for (size_t i = 0; i < v.size(); i++) {
			if (v[i] == '"' || v[i] == '\'') {
				const char q = v[i];
				string x;
				for (i++; i < v.size() && v[i] != q; i++) {
					i += q == '"' && v[i] == '\\' && i + 1 < v.size(); // \" y \\, solo entre comillas dobles
					x += v[i];
				}
				strings.push_back(x);
			}
		}
		if (k == "folder" && !strings.empty()) {
			c.folder = strings[0];
		} else if (k == "standard") {
			c.standard = v;
		} else if (k == "enabled") {
			c.enabled = v;
		} else if (k == "auto_includes") {
			c.auto_includes = v;
		} else if (k == "definitions") {
			c.definitions = strings;
		} else if (k == "includes") {
			c.includes = strings;
		}
	}
	if (c.standard != "20" && c.standard != "23") {
		throw Error{ "[cpp] standard tiene que ser 20 o 23, sin comillas" };
	}
	const fs::path p = fs::path(c.folder).lexically_normal(); // "./cpp/" es "cpp"
	c.folder = utf8(p.has_filename() ? p : p.parent_path());
	if (c.folder.empty() || c.folder == "." || c.folder == "gdt" || !c.folder.compare(0, 2, "..") || p.is_absolute()) {
		throw Error{ "[cpp] folder tiene que ser una carpeta dentro del juego, como \"cpp\"" };
	}
	return c;
}

// ─── Generación ──────────────────────────────────────────────────────────────
// Dónde se compiló: así gdt se encuentra aunque lo copies a tu PATH.
#ifndef GDT_HOME_DIR
#define GDT_HOME_DIR (fs::path(__FILE__).parent_path())
#endif
static fs::path home; // tools/gdt

static bool has_ext(const fs::path &p, std::initializer_list<const char *> l) {
	return std::any_of(l.begin(), l.end(), [&](const char *e) { return p.extension() == e; });
}

static vector<fs::path> source_files(const fs::path &dir) {
	vector<fs::path> v;
	for (const auto &e : fs::recursive_directory_iterator(dir)) {
		if (e.is_regular_file() && has_ext(e.path(), { ".hpp", ".h", ".hh", ".hxx", ".cpp", ".cc", ".cxx", ".c", ".inl", ".inc", ".ipp", ".tpp" })) {
			v.push_back(e.path());
		}
	}
	std::sort(v.begin(), v.end());
	return v;
}

static const char *EXTENSION = R"([configuration]
entry_symbol = "gdt_entry"
compatibility_minimum = "4.8"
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
android.debug.arm64 = "bin/libgame.android-arm64.debug.so"
android.release.arm64 = "bin/libgame.android-arm64.release.so"
android.debug.arm32 = "bin/libgame.android-arm32.debug.so"
android.release.arm32 = "bin/libgame.android-arm32.release.so"
android.debug.x86_64 = "bin/libgame.android-x86_64.debug.so"
android.release.x86_64 = "bin/libgame.android-x86_64.release.so"
android.debug.x86_32 = "bin/libgame.android-x86_32.debug.so"
android.release.x86_32 = "bin/libgame.android-x86_32.release.so"
ios.debug = "bin/game.ios.debug.xcframework"
ios.release = "bin/game.ios.release.xcframework"
)";

static void generate(const fs::path &game, const Config &cfg) {
	const fs::path dir = game / cfg.folder, out_dir = game / "gdt", gen = out_dir / "gen";
	const bool automatic = cfg.auto_includes != "false";
	if (cfg.enabled != "true") {
		throw Error{ "[cpp] enabled = false en game.toml" };
	}
	if (!fs::is_directory(dir)) {
		throw Error{ "no existe la carpeta '" + cfg.folder + "' ([cpp] folder)" };
	}

	std::map<string, string> godot_classes; // Node3D -> node3d.hpp
	{
		std::istringstream in(read_file(home / "godot-cpp/classes.txt"));
		string n, h;
		while (in >> n >> h) {
			godot_classes[n] = h;
		}
	}

	std::multimap<string, string> returned_by; // create_timer -> scene_tree_timer.hpp
	{
		std::istringstream in(read_file(home / "godot-cpp/methods.txt"));
		string m, h;
		while (in >> m >> h) {
			returned_by.emplace(m, h);
		}
	}

	vector<Source> F;
	vector<Class> candidates, classes;
	std::set<string> type_names; // clases y structs del juego, hereden de lo que hereden
	for (auto &p : source_files(dir)) {
		string text = read_file(p);
		if (!text.compare(0, 3, "\xEF\xBB\xBF")) { // BOM: solo vale al principio, y ahí va el #line
			text.erase(0, 3);
		}
		F.push_back({ fs::relative(p, game), text, {} });
		F.back().lex();
		find_classes(F.back(), F.size() - 1, 0, F.back().t.size(), "", candidates, type_names);
	}

	// Son de Godot las que heredan de Godot o de otra que ya lo es. En ese orden: Godot
	// exige registrar la base antes que la derivada.
	std::map<string, size_t> own_classes;
	auto is_godot_class = [&](const Class &c) {
		string text = c.base_text;
		text.erase(std::remove(text.begin(), text.end(), ' '), text.end()); // godot :: Node
		if (text == c.base) { // sin calificar: si el juego tiene un tipo con ese nombre, es el suyo
			return godot_classes.count(c.base) && !type_names.count(c.base);
		}
		return godot_classes.count(c.base) && (text == "godot::" + c.base || text == "::godot::" + c.base);
	};
	for (bool changed = true; changed;) {
		changed = false;
		for (auto &c : candidates) {
			if (!c.name.empty() && (is_godot_class(c) || own_classes.count(c.base))) {
				if (c.end >= F[c.f].t.size()) {
					F[c.f].error(c.brace, "falta el cierre de '{'");
				}
				if (!c.public_base) {
					F[c.f].error(c.brace, "'" + c.name + "' tiene que heredar con public: class " + c.name + " : public " + c.base_text);
				}
				if (own_classes.count(c.name) || godot_classes.count(c.name)) {
					F[c.f].error(c.brace, "ya existe una clase '" + c.name + "': en Godot los nombres son globales");
				}
				own_classes[c.name] = c.f;
				classes.push_back(c);
				c.name.clear();
				changed = true;
			}
		}
	}

	// Cada cabecera se registra en su propio .cpp: tocar una clase no recompila las demás, y lo
	// que declare un fichero (un `using namespace`, por ejemplo) no se cuela en los otros.
	std::map<size_t, string> bind, functions; // por fichero
	string decl, registrations, create, enter, release;
	int global_count = 0;
	std::set<string> headers;
	std::map<size_t, vector<Edit>> all_edits;
	for (auto &c : classes) {
		if (!has_ext(F[c.f].path, { ".hpp", ".h", ".hh", ".hxx" })) {
			if (c.manual) {
				continue; // GDExtension clásico en un .cpp: que se registre él
			}
			F[c.f].error(c.brace, "las clases de Godot van en un .hpp (los métodos pueden estar en el .cpp)");
		}
		if (!c.manual) {
			bind[c.f] += process_class(F[c.f], c, all_edits[c.f], utf8(game / F[c.f].path)) + "\n";
		}
		// Los nombres de clase son únicos en todo el juego, así que estos también.
		auto function = [&](const string &what, const string &param, const string &body) {
			const string f = "void " + what + "_" + c.name + "(" + param + ")";
			decl += f + ";\n";
			functions[c.f] += f + " {\n\t" + body + "\n}\n";
			return what + "_" + c.name;
		};
		const string t = "<" + c.qualified() + ">";
		registrations += "\t\t" + function("register", "", "::gdt::internal::register_class<" + c.qualified() + ", " + (c.tool ? "true" : "false") + ">();") + "();\n";
		if (c.global) {
			create += "\t\t" + function("create", "", "::gdt::internal::global_create" + t + "();") + "();\n";
			enter += "\t\t\t" + function("enter_tree", "::godot::Node *root", "::gdt::internal::global_enter_tree" + t + "(root);") + "(root);\n";
			release = "\t\t" + function("free", "", "::gdt::internal::global_free" + t + "();") + "();\n" + release; // al revés: el primero vive más
			global_count++;
		}
	}

	std::set<fs::path> written;
	auto put = [&](const fs::path &p, const string &t) {
		write_file(p, t);
		written.insert(p.lexically_normal());
	};
	for (size_t i = 0; i < F.size(); i++) {
		for (size_t k = 0; k < F[i].t.size(); k++) {
			if (F[i].is(k, "[[")) { // [[Range(0, 1)]] no es la clase Range
				k = F[i].closing(k);
			} else if (auto it = godot_classes.find(F[i].t[k].s); it != godot_classes.end()) {
				headers.insert(it->second);
			} else if (F[i].is(k + 1, "(")) { // get_tree()->create_timer(1)->...: la clase no se nombra
				for (auto [m, end] = returned_by.equal_range(F[i].t[k].s); m != end; ++m) {
					headers.insert(m->second);
				}
			}
		}
		string r;
		size_t pos = 0;
		auto &e = all_edits[i];
		std::sort(e.begin(), e.end(), [](const auto &a, const auto &b) { return a.a < b.a; });
		for (const auto &x : e) {
			r += F[i].text.substr(pos, x.a - pos) + x.s;
			pos = x.b;
		}
		r += F[i].text.substr(pos);
		// Los errores del compilador apuntan a tu fichero, no a esta copia.
		string const line_directive = "#line 1 \"" + utf8(game / F[i].path) + "\"\n";
		put(gen / "src" / F[i].path.lexically_relative(cfg.folder), (e.empty() ? "" : "#include \"gdt_class.hpp\"\n") + line_directive + r);
	}

	const string banner = "// Generated by gdt. Do not edit: it is overwritten on every build.\n";
	if (automatic) {
		string inc = banner + "// Included before every file of yours. Turn it off with [cpp] auto_includes = false.\n#pragma once\n";
		for (const auto &h : headers) {
			inc += "#include <godot_cpp/classes/" + h + ">\n";
		}
		put(gen / "common.hpp", inc + "#include \"gdt.hpp\"\n#include \"gdt_bind.hpp\"\n");
	}
	for (auto &[f, body] : functions) {
		// La tuya primero: con auto_includes = false, si le falta un include se ve aquí.
		const string h = utf8(F[f].path.lexically_relative(cfg.folder));
		put(gen / "bind" / fs::path(F[f].path.lexically_relative(cfg.folder)).concat(".cpp"),
				banner + "#include \"src/" + h + "\"\n#include \"gdt_bind.hpp\"\n\n" + bind[f] + "namespace gdt::generated {\n" + body + "} // namespace gdt::generated\n");
	}

	string r = banner + "#include \"gdt_bind.hpp\"\n#include <godot_cpp/godot.hpp>\n\n// Defined in bind/, one file per header of yours.\nnamespace gdt::generated {\n" +
			decl + "} // namespace gdt::generated\nusing namespace gdt::generated;\n\n";
	if (global_count) {
		r += R"(// Puts the [[Global]] nodes in the tree before the main scene. See globals_autoload().
class GDTGlobals : public ::godot::Node {
	GDCLASS(GDTGlobals, ::godot::Node)
	static void _bind_methods() {}

protected:
	void _notification(int p_what) {
		if (p_what == NOTIFICATION_PARENTED) { // when it enters the tree, /root is already busy
			::godot::Node *root = get_parent();
)" + enter + R"(		} else if (p_what == NOTIFICATION_READY) {
			queue_free();
		}
	}
};

)";
		registrations += "\t\tGDREGISTER_RUNTIME_CLASS(GDTGlobals)\n";
		create += "\t\t::gdt::internal::globals_autoload(\"res://gdt/globals.tscn\");\n";
		put(out_dir / "globals.tscn", "[gd_scene format=3]\n\n[node name=\"GDTGlobals\" type=\"GDTGlobals\"]\n");
	} else {
		fs::remove(out_dir / "globals.tscn");
	}

	r += R"(extern "C" GDExtensionBool GDE_EXPORT gdt_entry(GDExtensionInterfaceGetProcAddress p_get_proc, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_init) {
	::godot::GDExtensionBinding::InitObject init(p_get_proc, p_library, r_init);
	init.register_initializer([](::godot::ModuleInitializationLevel p_level) {
		if (p_level != ::godot::MODULE_INITIALIZATION_LEVEL_SCENE) {
			return;
		}
)" + registrations + create + R"(	});
	init.register_terminator([](::godot::ModuleInitializationLevel) {});
)" + (global_count ? "\tinit.register_shutdown_callback([]() {\n" + release + "\t});\n" : string()) +
			R"(	init.set_minimum_library_initialization_level(::godot::MODULE_INITIALIZATION_LEVEL_SCENE);
	return init.init();
}
)";
	put(gen / "register.cpp", r);
	put(out_dir / "game.gdextension", EXTENSION);
	put(out_dir / ".gitignore", "*\n");
	put(gen / ".gdignore", "");

	// Godot la descubriría solo al abrir el proyecto, pero entonces aborta al cerrarse
	// (4.7, visto con --import). Si ya está en su lista, no.
	const fs::path list = game / ".godot/extension_list.cfg";
	string l = fs::exists(list) ? read_file(list) : "";
	if (l.find("res://gdt/game.gdextension") == string::npos) {
		write_file(list, l + (l.empty() || l.back() == '\n' ? "" : "\n") + "res://gdt/game.gdextension\n");
	}

	// Lo leen clang-tidy (gdt analyze), que mira la copia, y clangd (Neovim, VS Code, CLion...), que mira
	// tu fichero. clangd ve todas las clases de Godot: autocompleta también las que aún no has usado.
	string flags = "-xc++\n-std=c++" + cfg.standard + "\n-Wno-unknown-attributes\n-DGDEXTENSION\n-DTHREADS_ENABLED\n-DDEBUG_ENABLED\n";
	for (const auto &d : { home / "godot-cpp/include", home / "godot-cpp/gen/include", home, gen }) {
		flags += "-I" + utf8(fs::absolute(d)) + "\n";
	}
	for (const auto &d : cfg.includes) {
		flags += "-I" + utf8(game / d) + "\n";
	}
	for (const auto &d : cfg.definitions) {
		flags += "-D" + d + "\n";
	}
	write_file(gen / "compile_flags.txt", flags + (automatic ? "-include\ncommon.hpp\n" : ""));
	write_file(dir / "compile_flags.txt", flags + "-Wno-pragma-once-outside-header\n" + (automatic ? "-include\ngodot-cpp/clangd.hpp\n" : ""));

	for (auto &p : source_files(gen)) { // restos de ficheros que ya no existen
		if (!written.count(p.lexically_normal())) {
			fs::remove(p);
		}
	}
	std::cout << "gdt: " << classes.size() << (classes.size() == 1 ? " clase" : " clases") << " en " << F.size()
			  << (F.size() == 1 ? " fichero\n" : " ficheros\n");
}

// ─── Compilación ─────────────────────────────────────────────────────────────
// Un argumento de la línea de comandos, tal cual: sin que la shell toque un $ ni unas comillas.
static string shell_text(const string &s) {
#ifdef _WIN32
	const string special = "\"";
#else
	const string special = "\"\\$`";
#endif
	string r = "\"";
	for (const char c : s) {
		r += (special.find(c) == string::npos ? "" : "\\") + string(1, c);
	}
	return r + "\"";
}
static string shell_path(const fs::path &p) { return shell_text(p.generic_string()); }

static void run(const string &c) {
	std::cout.flush();
#ifdef _WIN32
	int r = std::system(("\"" + c + "\"").c_str()); // cmd /c se come las comillas de fuera
#else
	int const r = std::system(c.c_str());
#endif
	if (r != 0) {
		throw Error{ "falló: " + c };
	}
}

#ifdef _WIN32
#define GDT_NULL "NUL"
#else
#define GDT_NULL "/dev/null"
#endif

static bool has_program(const string &program) { return std::system((program + " --version >" GDT_NULL " 2>&1").c_str()) == 0; }

static string env(const char *n) {
	const char *v = std::getenv(n);
	return v ? v : "";
}

static string capture(const string &c, int &status) {
#ifdef _WIN32
	FILE *p = _popen(("\"" + c + "\"").c_str(), "rb");
#else
	FILE *p = popen(c.c_str(), "r");
#endif
	if (!p) {
		throw Error{ "no se pudo ejecutar: " + c };
	}
	string r;
	std::array<char, 4096> b{};
	for (size_t n; (n = fread(b.data(), 1, b.size(), p)) > 0;) {
		r.append(b.data(), n);
	}
#ifdef _WIN32
	status = _pclose(p);
#else
	status = pclose(p);
#endif
	r.erase(std::remove(r.begin(), r.end(), '\r'), r.end()); // Windows
	while (!r.empty() && r.back() == '\n') {
		r.pop_back();
	}
	return r;
}

static string output_of(const string &c) {
	int status = 0;
	string r = capture(c, status);
	if (status != 0) {
		throw Error{ "falló: " + c };
	}
	return r;
}

static string host_target() {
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
	auto need_env = [&](const char *v, const string &what) {
		if (env(v).empty()) {
			throw Error{ o + " necesita " + what + " y la variable " + v };
		}
		return env(v);
	};
	string r;
	if (!o.compare(0, 8, "android-")) {
		string ndk = env("ANDROID_NDK_ROOT");
		const string sdk = env("ANDROID_HOME").empty() ? env("ANDROID_SDK_ROOT") : env("ANDROID_HOME");
		if (ndk.empty() && !sdk.empty() && fs::is_directory(fs::path(sdk) / "ndk")) {
			for (const auto &e : fs::directory_iterator(fs::path(sdk) / "ndk")) { // el más nuevo que haya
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
		r = " -DCMAKE_TOOLCHAIN_FILE=" + shell_path(fs::path(ndk) / "build/cmake/android.toolchain.cmake") +
				" -DANDROID_ABI=" + it->second + " -DANDROID_PLATFORM=android-24 -DANDROID_STL=c++_static";
	} else if (o == "web") {
		r = " -DCMAKE_TOOLCHAIN_FILE=" + shell_path(fs::path(need_env("EMSDK", "Emscripten")) / "upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake");
	} else if (o == "ios") {
		r = " -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0";
	} else if (o == "macos") {
		r = " \"-DCMAKE_OSX_ARCHITECTURES=x86_64;arm64\" -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0";
	} else if (!o.compare(0, 8, "windows-") && !host_target().compare(0, 7, "windows")) {
		return " -A " + string(o == "windows-arm64" ? "ARM64" : "x64"); // Visual Studio, sin Ninja
	} else if (!o.compare(0, 8, "windows-")) {
		const string prefix = (o == "windows-arm64" ? "aarch64" : "x86_64") + string("-w64-mingw32-");
		r = " -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_CXX_COMPILER=" + prefix + "g++ -DCMAKE_C_COMPILER=" + prefix + "gcc -DCMAKE_RC_COMPILER=" + prefix + "windres";
	} else if (o == "linux-arm64" || o == "linux-x86_64") {
		if (o != host_target() && env("CXX").empty()) {
			throw Error{ o + " necesita un compilador cruzado en las variables CC y CXX" };
		}
		if (o != host_target()) {
			r = " -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=" + string(o == "linux-arm64" ? "aarch64" : "x86_64");
		}
	} else {
		throw Error{ "no conozco el objetivo '" + o +
			"'. Hay: linux-x86_64, linux-arm64, windows-x86_64, windows-arm64, macos, web, ios, android (o una sola: android-arm64, android-arm32, android-x86_64, android-x86_32)" };
	}
	static const bool ninja = has_program("ninja");
	return (ninja ? " -G Ninja" : "") + r;
}

// Los miembros públicos que el compilador no ha podido exponer. Los deja escritos dentro de la
// librería de debug (GDT_NOTE en gdt.hpp): es la única forma igual en todos los compiladores.
static void report_not_exposed(const fs::path &game, const fs::path &library) {
	const string content = read_file(library), marker = "GDT_NOTE|";
	size_t width = 0;
	vector<std::array<string, 3>> v;
	for (size_t i = content.find(marker); i != string::npos; i = content.find(marker, i + 1)) {
		const string n = content.substr(i + marker.size(), content.find('\0', i) - i - marker.size());
		const size_t a = n.find('|'), b = n.find('|', a + 1);
		if (a == string::npos || b == string::npos) {
			continue;
		}
		v.push_back({ n.substr(0, a), n.substr(a + 1, b - a - 1), n.substr(b + 1) });
	}
	auto key = [](const string &d) { // "cpp/x.hpp:12" -> por número, no por texto
		const size_t p = d.rfind(':');
		return std::make_pair(d.substr(0, p), std::atoi(d.c_str() + p + 1));
	};
	std::sort(v.begin(), v.end(), [&](auto &x, auto &y) { return std::make_pair(key(x[0]), x[1]) < std::make_pair(key(y[0]), y[1]); });
	v.erase(std::unique(v.begin(), v.end()), v.end());
	for (auto &n : v) {
		width = std::max(width, n[0].size() + n[1].size());
	}
	string t = "# Public members that Godot cannot see. They work normally in C++.\n"
			   "# If it is on purpose, mark it [[Hidden]] and it will leave this list.\n\n";
	for (auto &n : v) {
		t += n[0] + "  " + n[1] + string(width - n[0].size() - n[1].size(), ' ') + "  " + n[2] + "\n";
	}
	write_file(game / "gdt/not_exposed.txt", t + (v.empty() ? "None: everything public is exposed.\n" : ""));
	if (!v.empty()) {
		std::cout << "gdt: " << v.size() << (v.size() == 1 ? " miembro público" : " miembros públicos") << " sin exponer a Godot: gdt/not_exposed.txt\n";
	}
}

static void compile(const fs::path &game, const Config &cfg, const string &target, const string &build_type) {
	if (build_type != "debug" && build_type != "release") {
		throw Error{ "el tipo es debug o release, no '" + build_type + "'" };
	}
	const string base = " -DGDT_BUILD_TYPE=" + build_type + " -DGDT_TARGET=" + target + " -DCMAKE_BUILD_TYPE=Release" + toolchain(target);
	const unsigned jobs = std::max(1u, std::thread::hardware_concurrency());
	auto cmake = [&](const fs::path &src, const fs::path &out, const string &extra) {
		// La configuración se guarda: solo se repite si cambia algo.
		const string command = "cmake -S " + shell_path(src) + " -B " + shell_path(out) + base + extra + " -Wno-dev";
		const fs::path marker = out / "gdt-command.txt";
		if (!fs::exists(marker) || read_file(marker) != command) {
			fs::remove_all(out);
			run(command + " >" GDT_NULL);
			write_file(marker, command);
		}
		run("cmake --build " + shell_path(out) + " --config Release --parallel " + std::to_string(jobs) + (host_target().rfind("windows", 0) ? "" : " -- -nologo -v:q -nr:false" /* que MSBuild no deje procesos vivos */));
	};

	// godot-cpp se compila una vez por objetivo y lo comparten todos tus juegos.
	const fs::path cache = env("GDT_CACHE").empty() ? home / ".cache" : fs::path(env("GDT_CACHE"));
	const fs::path cpp = cache / (target + "-" + build_type);
	// Con qué se compiló: tras un `gdt update` que traiga otro godot-cpp hay que rehacerlo.
	const string key = read_file(home / "godot-cpp/VERSION") + read_file(home / "common.cmake") + read_file(home / "godot-cpp/CMakeLists.txt") + base + env("CXX");
	if (!fs::exists(cpp / "ready") || read_file(cpp / "ready") != key) {
		fs::remove(cpp / "gdt-command.txt"); // desde cero
		std::cout << "gdt: compilando godot-cpp para " << target << " (" << build_type << "). Solo la primera vez, unos minutos.\n";
		cmake(home / "godot-cpp", cpp, "");
		write_file(cpp / "ready", key);
	}

	string defaults, include_dirs;
	for (const auto &d : cfg.definitions) {
		defaults += (defaults.empty() ? "" : ";") + d;
	}
	for (const auto &d : cfg.includes) {
		include_dirs += (include_dirs.empty() ? "" : ";") + (game / d).generic_string();
	}
	cmake(home, game / "gdt" / "obj" / (target + "-" + build_type),
			" -DGDT_GAME_DIR=" + shell_path(game) + " -DGDT_SOURCE_DIR=" + shell_path(game / cfg.folder) + " -DGDT_GODOT_CPP_DIR=" + shell_path(cpp) + " -DGDT_CXX_STANDARD=" + cfg.standard + " -DGDT_AUTO_INCLUDES=" + (cfg.auto_includes == "false" ? "OFF" : "ON") + " " + shell_text("-DGDT_DEFINITIONS=" + defaults) + " " + shell_text("-DGDT_INCLUDES=" + include_dirs));
	write_file(game / "gdt" / "obj" / ".gdignore", "");
	if (build_type == "debug") {
		for (const auto &e : fs::directory_iterator(game / "gdt/bin")) {
			if (e.is_regular_file() && e.path().stem() == "game." + target + ".debug" && !has_ext(e.path(), { ".pdb", ".lib", ".exp" })) {
				report_not_exposed(game, e.path());
			}
		}
	}
	std::cout << "gdt: listo, " << target << " " << build_type << "\n";
}

// Solo tu código. Devuelve si está limpio.
static bool analyze(const fs::path &game, const Config &cfg) {
	const bool tidy = has_program("clang-tidy"), cppcheck = has_program("cppcheck");
	if (!tidy && !cppcheck) {
		throw Error{ "gdt analyze necesita clang-tidy o cppcheck, y no encuentro ninguno. Son opcionales: el resto de gdt no los usa" };
	}
	std::cout << (tidy ? "" : "gdt: no encuentro clang-tidy, sigo solo con cppcheck\n") << (cppcheck ? "" : "gdt: no encuentro cppcheck, sigo solo con clang-tidy\n");
	generate(game, cfg);

	const fs::path gen = game / "gdt/gen/src";
	vector<fs::path> mine;
	string list;
	for (const fs::path &p : source_files(game / cfg.folder)) {
		if (has_ext(p, { ".hpp", ".h", ".hh", ".hxx", ".cpp", ".cc", ".cxx" })) {
			mine.push_back(p.lexically_relative(game / cfg.folder));
			list += utf8(p.lexically_relative(game)) + "\n";
		}
	}
	bool clean = true;
	if (cppcheck) {
		write_file(game / "gdt/gen/analyze.txt", list);
		int status = 0;
		const string r = capture("cppcheck --quiet --enable=warning,performance,portability --std=c++20 --language=c++ --inline-suppr --error-exitcode=1"
								  " \"--template={file}:{line}:{column}: {severity}: {message} [cppcheck-{id}]\" --file-list=gdt/gen/analyze.txt 2>&1", status);
		std::cout << r << (r.empty() ? "" : "\n");
		clean = r.empty() && status == 0;
	}
	if (tidy) {
		// Tu .clang-tidy manda. Sin él: fallos de verdad y rendimiento, nada de estilo.
		const string checks = fs::exists(game / ".clang-tidy") ? "" : " \"--checks=-*,bugprone-*,clang-analyzer-*,performance-*,-performance-enum-size,-bugprone-easily-swappable-parameters,"
				"-bugprone-narrowing-conversions,-bugprone-implicit-widening-of-multiplication-result\"";
		// Sin avisos de las cabeceras que incluyes: las tuyas ya se miran una a una, y desde LLVM 22 saldrían las de godot-cpp.
		vector<string> r(mine.size());
		std::atomic<size_t> next_index = 0;
		auto worker = [&] {
			for (size_t i; (i = next_index++) < mine.size();) {
				const fs::path copied = gen / mine[i];
				int status = 0;
				try {
					string const s = capture("clang-tidy --quiet --header-filter=//none -p " + shell_path(game / "gdt/gen") + checks + " " + shell_path(copied) + " 2>" GDT_NULL, status);
					// Mira la copia, que tiene el #line y lo que va antes: se traduce a tu fichero.
					const string t = read_file(copied);
					const auto extra = std::count(t.begin(), t.begin() + std::ptrdiff_t(t.find("#line 1 ")), '\n') + 1;
					const std::regex position(R"(^(.*):(\d+)(:\d+: \w+: .*)$)");
					std::istringstream in(s);
					for (string l; std::getline(in, l);) {
						std::smatch m;
						if (!std::regex_match(l, m, position)) {
							continue; // el trozo de código: lleva los números de línea de la copia
						}
						const bool yours = fs::path(m[1].str()).lexically_normal() == copied.lexically_normal();
						r[i] += (yours ? utf8(cfg.folder / mine[i]) + ":" + std::to_string(std::stol(m[2]) - extra) + m[3].str() : l) + "\n";
					}
				} catch (const std::exception &e) {
					r[i] = string(e.what()) + "\n";
				}
				if (status != 0 && r[i].empty()) {
					r[i] = "clang-tidy ha fallado con " + utf8(mine[i]) + "\n";
				}
			}
		};
		vector<std::thread> threads(std::max(1U, std::thread::hardware_concurrency()));
		for (auto &h : threads) {
			h = std::thread(worker);
		}
		for (auto &h : threads) {
			h.join();
		}
		for (const string &x : r) {
			std::cout << x;
			clean = clean && x.empty();
		}
	}
	std::cout << (clean ? "gdt: nada que objetar\n" : "gdt: hay avisos que mirar\n");
	return clean;
}

[[noreturn]] static void watch(const fs::path &game) {
	auto fingerprint = [&] {
		string h;
		std::error_code ec;
		auto add_to_print = [&](const fs::path &p) {
			h += p.string() + std::to_string(static_cast<long long>(fs::last_write_time(p, ec).time_since_epoch().count()));
		};
		add_to_print(game / "game.toml");
		for (auto &p : source_files(game / read_config(game).folder)) {
			add_to_print(p);
		}
		return h;
	};
	std::cout << "gdt: vigilando. Guarda un fichero y vuelve a la ventana de Godot. Ctrl+C para salir.\n";
	string before, last_message;
	int failures = 0;
	auto warn = [&](const string &m) { // una vez, no cinco por segundo
		if (m != last_message) {
			std::cerr << m << "\n";
		}
		last_message = m;
	};
	for (;; std::this_thread::sleep_for(std::chrono::milliseconds(200))) {
		try {
			string const h = fingerprint();
			if (h == before) {
				continue;
			}
			before = h;
			last_message.clear();
			auto t0 = std::chrono::steady_clock::now();
			Config const c = read_config(game);
			generate(game, c);
			compile(game, c, host_target(), "debug");
			std::cout << "gdt: " << std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() << " s" << std::endl;
		} catch (const Error &e) {
			warn(e.what()); // se sigue vigilando: lo normal es estar a medias
		} catch (const fs::filesystem_error &e) { // el editor de texto puede estar guardando
			if (++failures > 5) { // más de un segundo seguido: no es eso
				warn(string("gdt: ") + e.what());
			}
			before.clear(); // que lo reintente aunque no cambie nada más
			continue;
		}
		failures = 0;
	}
}

// ─── Versión de los workflows: new, update, eject ────────────────────────────
// Un juego usa los workflows de godot_template de una de estas dos formas:
//   fijado    sus .yml los llaman con `uses: .../export.yml@<commit>`
//   ejectado  los lleva copiados, y .github/gdt.lock dice de qué commit salieron
static fs::path template_repo() { return home.parent_path().parent_path(); }

static string git(const string &c) { return output_of("git -C " + shell_path(template_repo()) + " " + c); }

// Va a una línea de comandos y a un .yml.
static void check_ref(const string &r) {
	if (r.empty() || r[0] == '-' || r.find("..") != string::npos ||
			r.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._/-") != string::npos) {
		throw Error{ "'" + r + "' no es una rama ni un commit válidos" };
	}
}

static string fetch(const string &ref) {
	check_ref(ref);
	if (ref.size() >= 7 && ref.find_first_not_of("0123456789abcdef") == string::npos) {
		try { // un commit que ya está aquí. Corto, como los que enseña gdt, el servidor no lo aceptaría
			return git("log -1 --format=%H " + ref + " --");
		} catch (const Error &) { // habrá que traerlo
		}
	}
	git("fetch -q origin " + ref);
	return git("rev-parse FETCH_HEAD");
}

// Los ficheros de un commit, sin tocar tu copia de godot_template.
struct Version {
	fs::path dir;
	explicit Version(const string &sha) {
		check_ref(sha);
		dir = fs::temp_directory_path() / ("gdt-" + sha.substr(0, 12) + "-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
		git("worktree add -q --detach " + shell_path(dir) + " " + sha);
	}
	~Version() {
		try {
			git("worktree remove --force " + shell_path(dir));
		} catch (const Error &) { // es temporal: que se quede no rompe nada
		}
	}
	Version(const Version &) = delete;

	// Lo que se lleva un juego ejectado: todo lo que usan los workflows.
	std::set<string> files() const {
		std::set<string> r;
		for (const char *root : { ".github", "tools", "_ci" }) {
			if (!fs::exists(dir / root)) {
				continue;
			}
			for (const auto &e : fs::recursive_directory_iterator(dir / root)) {
				string const p = e.path().lexically_relative(dir).generic_string();
				if (e.is_regular_file() && !!p.compare(0, 18, "tools/gdt/pruebas/") && p != ".github/workflows/gdt.yml") { // las pruebas de gdt
					r.insert(p);
				}
			}
		}
		return r;
	}
};

static string strip_cr(string s) { // git en Windows puede cambiar los finales de línea
	s.erase(std::remove(s.begin(), s.end(), '\r'), s.end());
	return s;
}
static bool same_content(const fs::path &a, const fs::path &b) {
	return fs::exists(a) && fs::exists(b) && strip_cr(read_file(a)) == strip_cr(read_file(b));
}
static void copy_to(const fs::path &a, const fs::path &b) {
	fs::create_directories(b.parent_path());
	fs::copy_file(a, b, fs::copy_options::overwrite_existing);
}

static const std::regex USES(R"((uses:[ \t]*[\w.-]+/godot_template/\.github/workflows/[\w.-]+@)([\w./-]+)([ \t]*#[^\r\n]*)?)");

static vector<fs::path> workflows(const fs::path &game) {
	vector<fs::path> v;
	if (fs::is_directory(game / ".github/workflows")) {
		for (const auto &e : fs::directory_iterator(game / ".github/workflows")) {
			if (has_ext(e.path(), { ".yml", ".yaml" })) {
				v.push_back(e.path());
			}
		}
	}
	return v;
}

// Fija los `uses:` a un commit. Devuelve el que había antes; "" si no hay ninguno.
static string pin(const fs::path &game, const string &sha) {
	string before;
	for (const auto &p : workflows(game)) {
		string const t = read_file(p);
		std::smatch m;
		if (std::regex_search(t, m, USES)) {
			before = m[2];
			write_file(p, std::regex_replace(t, USES, "$01" + sha /* $1 + "24..." sería $12 */ + "  # " + git("log -1 --format=%cs " + sha)));
		}
	}
	return before;
}

static fs::path lock(const fs::path &game) { return game / ".github/gdt.lock"; }

static void write_lock(const fs::path &game, const string &sha) {
	write_file(lock(game), "# Commit de godot_template del que salen los workflows. Lo usa `gdt update`.\n" + sha + "\n");
}
static string read_lock(const fs::path &game) {
	std::istringstream in(read_file(lock(game)));
	string l;
	while (std::getline(in, l)) {
		l = strip_cr(l);
		if (!l.empty() && l[0] != '#') {
			check_ref(l);
			return l;
		}
	}
	throw Error{ ".github/gdt.lock no dice de qué commit salen los workflows" };
}

static void show_changes(const string &before, const string &sha) {
	try {
		check_ref(before);
		const string l = git("log --no-merges --format=\"  %s\" -20 " + before + ".." + sha);
		std::cout << (l.empty() ? "" : l + "\n");
	} catch (const Error &) { // venía de una rama, o de un commit que ya no existe
	}
}

static void update_tool(const string &sha) {
	// El C++ se compila aquí con esta copia y en la CI con la fijada: que sean la misma.
	const string source = read_file(home / "gdt.cpp");
	try {
		if (git("rev-parse HEAD") != sha) {
			git("cat-file -e " + sha + ":tools/gdt/gdt.cpp");
			git("merge -q --ff-only " + sha);
		}
		if (git("rev-parse HEAD") != sha) { // más antiguo que tu copia: retrocede, si no tiene commits tuyos
			git("merge-base --is-ancestor HEAD origin/main");
			git("reset -q --keep " + sha); // se niega si pisaría cambios sin guardar
			std::cout << "gdt: tu copia de godot_template también ha vuelto a " << sha.substr(0, 7) << "\n";
		}
	} catch (const Error &) {
		std::cout << "gdt: aviso: no he podido actualizar " << template_repo().generic_string() << " (¿otra rama, commits tuyos o cambios sin guardar?).\n"
				  << "     Tu PC y la CI compilarán el C++ con versiones distintas.\n";
		return;
	}
	if (read_file(home / "gdt.cpp") != source) {
		std::cout << "gdt: gdt.cpp ha cambiado. Recompílalo como cuando la instalaste (docs/gdt.md).\n";
	}
}

static void update(const fs::path &game, const string &ref) {
	const bool ejected = fs::exists(lock(game));
	const string sha = fetch(ref);

	if (!ejected) {
		const string before = pin(game, sha);
		if (before.empty()) {
			throw Error{ "este juego no usa los workflows de godot_template: no hay ningún `uses:` en .github/workflows" };
		}
		std::cout << (before == sha ? "gdt: ya estaba en la última versión, " : "gdt: workflows fijados a ") << sha.substr(0, 7) << "\n";
		if (before != sha) {
			show_changes(before, sha);
		}
		update_tool(sha);
		return;
	}

	const string before = read_lock(game);
	if (before == sha) {
		std::cout << "gdt: ya estaba en la última versión, " << sha.substr(0, 7) << "\n";
		return;
	}
	try {
		git("cat-file -e " + before);
	} catch (const Error &) {
		git("fetch -q origin " + before);
	}
	Version old_version(before), new_version(sha);
	std::set<string> all = old_version.files();
	all.merge(new_version.files());
	int changed_count = 0;
	vector<string> modified;
	for (const auto &f : all) {
		const fs::path v = old_version.dir / f, n = new_version.dir / f, m = game / f;
		if (same_content(v, n) || same_content(m, n)) {
			continue; // aquí no ha cambiado, o ya lo tienes
		}
		const bool untouched = fs::exists(v) ? same_content(m, v) : !fs::exists(m);
		if (!untouched) {
			if (fs::exists(m) || fs::exists(n)) {
				modified.push_back(f);
			}
		} else if (fs::exists(n)) {
			copy_to(n, m);
			changed_count++;
		} else {
			fs::remove(m);
			changed_count++;
		}
	}
	write_lock(game, sha);
	std::cout << "gdt: " << before.substr(0, 7) << " -> " << sha.substr(0, 7) << ", " << changed_count << " ficheros actualizados\n";
	show_changes(before, sha);
	if (!modified.empty()) {
		std::cout << "gdt: estos los has cambiado tú y también han cambiado aquí. NO los he tocado:\n";
		for (const auto &f : modified) {
			std::cout << "  " << f << "\n     git -C " << shell_path(template_repo()) << " diff " << before.substr(0, 12) << " " << sha.substr(0, 12) << " -- " << f << "\n";
		}
	}
	update_tool(sha);
}

static void eject(const fs::path &game) {
	if (fs::exists(lock(game))) {
		throw Error{ "este juego ya tiene los workflows copiados" };
	}
	vector<fs::path> callers;
	string sha;
	for (auto &p : workflows(game)) {
		const string t = read_file(p);
		std::smatch m;
		if (std::regex_search(t, m, USES)) {
			callers.push_back(p);
			sha = m[2];
		}
	}
	if (callers.empty()) {
		throw Error{ "este juego no usa los workflows de godot_template" };
	}
	sha = fetch(sha); // la versión que ya usas, no la última: ejectar no cambia nada
	Version const v(sha);
	const auto copied_files = v.files();
	for (const auto &f : copied_files) {
		const fs::path d = game / f;
		if (fs::exists(d) && !same_content(d, v.dir / f) && std::find(callers.begin(), callers.end(), d) == callers.end()) {
			throw Error{ "ya existe " + f + " y es distinto: muévelo antes de seguir. No he tocado nada" };
		}
	}
	for (auto &p : callers) {
		fs::remove(p); // los sustituyen los completos
	}
	for (const auto &f : copied_files) {
		copy_to(v.dir / f, game / f);
	}
	write_lock(game, sha);
	std::cout << "gdt: " << copied_files.size() << " ficheros copiados (" << sha.substr(0, 7) << "). Los workflows ya son tuyos:\n"
			  << "     cambia lo que quieras, y `gdt update` seguirá actualizando lo que no toques.\n";
}

static void create_game(const fs::path &dst) {
	const fs::path repo = template_repo();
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
		sha = fetch("main");
	} catch (const Error &) { // sin red
		sha = git("rev-parse origin/main");
	}
	pin(dst, sha);
	std::cout << "gdt: juego creado en " << dst.string() << "\n     cd " << dst.string() << " && gdt build, y ábrelo con Godot\n";
}

// tools/gdt, para que baste con `clang++ ruta/gdt.cpp -o gdt`: junto al ejecutable, desde su
// carpeta por la ruta con que se compiló, o en el repositorio donde esté.
static fs::path find_home() {
	if (!env("GDT_HOME").empty()) {
		return env("GDT_HOME");
	}
	std::error_code ec;
#if defined(__linux__)
	const fs::path self = fs::read_symlink("/proc/self/exe", ec);
#elif defined(__APPLE__)
	char buffer[4096];
	uint32_t size = sizeof(buffer);
	const fs::path self = _NSGetExecutablePath(buffer, &size) == 0 ? fs::weakly_canonical(buffer, ec) : fs::path();
#else
	const fs::path self = fs::weakly_canonical(_pgmptr, ec); // argv[0] puede ser solo "gdt"
#endif
	for (fs::path d = self.parent_path(); !d.empty(); d = d.parent_path()) {
		for (const fs::path &p : { d, d / GDT_HOME_DIR, d / "tools/gdt" }) { // d / absoluta es la absoluta
			if (fs::exists(p / "godot-cpp/classes.txt", ec)) {
				return fs::weakly_canonical(p);
			}
		}
		if (d == d.parent_path()) {
			break;
		}
	}
	throw Error{ "no encuentro tools/gdt. Compila gdt con la ruta completa de gdt.cpp, o define GDT_HOME" };
}

int main(int argc, char **argv) {
	vector<string> a(argv + 1, argv + argc);
	try {
		home = find_home();
		const fs::path game = fs::current_path();
		const string command = a.empty() ? "" : a[0];
		if (command == "gen") {
			generate(game, read_config(game));
		} else if (command == "build") {
			string build_type = "debug", target = host_target();
			for (size_t i = 1; i < a.size(); i++) {
				(a[i] == "debug" || a[i] == "release" ? build_type : target) = a[i];
			}
			Config const c = read_config(game);
			generate(game, c);
			if (target == "android") {
				for (const char *abi : { "arm64", "arm32", "x86_64", "x86_32" }) {
					compile(game, c, string("android-") + abi, build_type);
				}
			} else {
				compile(game, c, target, build_type);
			}
		} else if (command == "analyze" && a.size() == 1) {
			return analyze(game, read_config(game)) ? 0 : 1;
		} else if (command == "watch") {
			watch(game);
		} else if (command == "new" && a.size() == 2) {
			create_game(a[1]);
		} else if (command == "update" && a.size() <= 2) {
			update(game, a.size() == 2 ? a[1] : "main");
		} else if (command == "eject" && a.size() == 1) {
			eject(game);
		} else {
			std::cout << "gdt new <carpeta>                      crea un juego\n"
						 "gdt build [objetivo] [debug|release]   compila el C++. Objetivos: web, android, ios, macos,\n"
						 "                                       windows-x86_64, linux-arm64... Sin él, este PC\n"
						 "gdt watch                              recompila al guardar\n"
						 "gdt analyze                            busca fallos en tu C++ con cppcheck y clang-tidy\n"
						 "gdt update [rama|commit]               actualiza los workflows del juego\n"
						 "gdt eject                              los copia dentro, para personalizarlos\n";
			return command.empty() || command == "help" || command == "--help" ? 0 : 2;
		}
	} catch (const Error &e) {
		std::cerr << e.what() << "\n";
		return 1;
	} catch (const std::exception &e) {
		std::cerr << "gdt: " << e.what() << "\n";
		return 1;
	}
}
