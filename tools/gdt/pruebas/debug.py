#!/usr/bin/env python3
"""Busca fallos en gdt con casos generados. Lo lanza debug.sh; uso suelto:

    debug.py fuzz|noise|oracle <gdt> <segundos> [semilla]

fuzz    C++ roto a propósito: gdt puede dar un error, pero no cerrarse ni leer donde no debe.
noise   comentarios, saltos de línea y CRLF entre palabras: no pueden cambiar lo generado.
oracle  C++ válido al azar: gdt tiene que ver los mismos miembros que clang.
"""
import glob, json, os, random, re, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
SANITIZERS = dict(
    ASAN_OPTIONS="exitcode=77:strict_string_checks=1:detect_stack_use_after_return=1",
    UBSAN_OPTIONS="exitcode=77:print_stacktrace=1",
)
ENV = dict(os.environ, GDT_HOME=os.path.dirname(HERE), **SANITIZERS)


def sources():
    """Las cabeceras de las pruebas y los ejemplos de la guía."""
    r = {os.path.basename(f): open(f, newline="", encoding="utf-8").read()
         for f in sorted(glob.glob(HERE + "/cpp/**/*.hpp", recursive=True))}
    guide = open(HERE + "/../../../docs/cpp.md", encoding="utf-8").read()
    for i, code in enumerate(re.findall(r"^```cpp\n(// cpp/.*?)^```", guide, re.S | re.M)):
        r["cpp.md#%d" % i] = code
    return r


class Game:
    def __init__(self, gdt):
        self.gdt, self.tmp = os.path.abspath(gdt), tempfile.TemporaryDirectory()
        self.dir = self.tmp.name
        os.mkdir(self.dir + "/cpp")
        with open(self.dir + "/game.toml", "w") as f:
            f.write("[cpp]\nenabled = true\n")

    def run(self, code):
        """(código de salida, stderr, lo generado). Un fallo de memoria o un cuelgue es -1."""
        with open(self.dir + "/cpp/a.hpp", "w", newline="", encoding="utf-8") as f:
            f.write(code)
        try:
            p = subprocess.run([self.gdt, "gen"], cwd=self.dir, env=ENV, capture_output=True, timeout=20)
        except subprocess.TimeoutExpired:
            return -1, "no termina", ""
        err = p.stderr.decode(errors="replace")
        broken = "Sanitizer" in err or "runtime error" in err or "terminate" in err
        # 1 es también lo que da un fallo raro: un error de verdad dice dónde.
        if broken or p.returncode not in (0, 1) or (p.returncode == 1 and ": error: " not in err):
            return -1, err, ""
        out = self.dir + "/gdt/gen/bind/a.hpp.cpp"
        ok = p.returncode == 0 and os.path.exists(out)
        return p.returncode, err, open(out, encoding="utf-8", errors="replace").read() if ok else ""


def report(name, code, detail):
    path = os.path.join(tempfile.gettempdir(), "gdt-%s-%d.hpp" % (name, os.getpid()))
    with open(path, "w", newline="", encoding="utf-8") as f:
        f.write(code)
    print("  ❌ %s: caso guardado en %s\n%s" % (name, path, detail[:2500]))
    sys.exit(1)


# ─── fuzz ────────────────────────────────────────────────────────────────────
PIECES = ["{", "}", "(", ")", "[[", "]]", "[", "]", "<", ">", '"', "'", 'R"(', ')"', "/*", "*/", "//", "\\\n", "\\\r\n", "\\", "#if 0\n",
          "#else\n", "#endif\n", "#ifdef A\n", "::", ";", ",", "=", ":", "operator", "template", "template <", "class X : public Node {", "struct",
          "friend", "public:", "[[Signal]] void s(", "[[Setter(", "[[Range]]", '[[Group(U"', "~", "namespace a {", "inline", "try", "requires",
          "__attribute__((", 'extern "C" {', "\r\n", "ñ", "\0", "enum", "final", "...", "&&", "->"]


def fuzz(gdt, until):
    game, base, n = Game(gdt), list(sources().values()), 0
    while time.time() < until:
        s = random.choice(base)
        if random.random() < 0.5:
            a = random.randrange(len(s) + 1)
            s = s[a:a + random.choice([50, 300, 1500, 99999])]
        for _ in range(random.choice([1, 1, 2, 5, 20])):
            i, r = random.randrange(len(s) + 1), random.random()
            if r < 0.5:
                s = s[:i] + random.choice(PIECES) + s[i:]
            elif r < 0.85:
                s = s[:i] + s[i + random.choice([1, 1, 2, 8, 60]):]
            else:
                j = random.randrange(len(s) + 1)
                s = s[:i] + s[j:j + 40] + s[i:]
        code, err, _ = game.run(s)
        n += 1
        if code == -1:
            report("fuzz", s, err)
    return "%d archivos rotos, ningún cierre" % n


# ─── noise ───────────────────────────────────────────────────────────────────
TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|(?<!\w)#(?:[^\n\\]|\\\r\n|\\.)*?(?=\n|//)|(?:u8|[uUL])?R"(\w*)\(.*?\)\1"'
                   r'|(?:u8|[uUL])?"(?:[^"\\\n]|\\\r\n|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|\d[\w.\']*|\w+|::|->|\[\[|\]\]|\s+|.', re.S)


def noise(gdt, until):
    game, n = Game(gdt), 0

    def generated(code):
        rc, err, out = game.run(code)
        if rc:
            return "ERROR " + re.sub(r"a\.hpp:\d+", "", err)
        out = re.sub(r"a\.hpp:\d+", "", re.sub(r"^#line.*\n", "", out, flags=re.M))
        return re.sub(r"\s+", "", out)

    cases = {name: (code, generated(code)) for name, code in sources().items()}
    first = True
    while first or time.time() < until:  # al menos una vuelta entera
        for name, (code, expected) in cases.items():
            tokens = [m.group(0) for m in TOKEN.finditer(code)]
            for mode in ("comments", "lines", "crlf"):
                out = []
                for i, t in enumerate(tokens):
                    out.append(t)
                    after = tokens[i + 1] if i + 1 < len(tokens) else ""
                    if t[:2] == "//" or t[0] == "#" or after[:1] == "#" or t.isspace():
                        continue
                    if mode == "comments" and random.random() < 0.5:
                        out.append(random.choice(["/* } */", '/* " */', "/*[[*/", "/*'*/"]))
                    elif mode == "lines" and random.random() < 0.5:
                        out.append(random.choice(["\n", " // }\n"]))
                s = "".join(out)
                if mode == "crlf":
                    s = s.replace("\r\n", "\n").replace("\n", "\r\n")
                n += 1
                if (got := generated(s)) != expected:
                    k = next((i for i, (x, y) in enumerate(zip(got, expected)) if x != y), min(len(got), len(expected)))
                    a = max(0, k - 80)
                    report("noise", s, "%s (%s)\n  esperado: %s\n  sale:     %s" % (name, mode, expected[a:k + 120], got[a:k + 120]))
        first = False
    return "%d variantes con ruido, mismo resultado" % n


# ─── oracle ──────────────────────────────────────────────────────────────────
PRELUDE = """
namespace godot { class Object { public: virtual ~Object() = default; }; class Node : public Object {}; class Node2D : public Node {}; }
using namespace godot;
constexpr int X = 1, Y = 2, Z = 3;
template <class... T> struct Pack { constexpr Pack() {} template <class... A> constexpr Pack(A...) {} static constexpr int value = 4; };
template <int... N> struct Ints { constexpr Ints() {} template <class... A> constexpr Ints(A...) {} static constexpr int value = 5; };
template <class T> constexpr T same(T v) { return v; }
template <class T, class U> struct Mix { T t{}; U u{}; };
struct Point { int x = 0, y = 0; };
enum class Mode { A, B };
#define EXPORTED
#define TWICE(x) ((x) * 2)
"""
TYPES = ["int", "bool", "unsigned int", "long long", "const int", "Point", "::Point", "Pack<int, bool>", "Pack<Pack<int>, Ints<1, 2>>", "Ints<(X > 0), 2>",
         "Ints<X == 1, X != 2, X <= 3>", "Mix<int, Pack<int, int>>", "Node *", "const Node *", "godot::Node2D *", "Mode", "enum Mode", "decltype(X)", "struct Point",
         "Pack<int (*)(int, bool)>", "Pack<int(bool)>", "volatile int", "Pack<>", "Ints<X < Y, 3>", "Ints<X << 1, X >= 2>"]
NUMBERS = ["1", "0x1F", "1'000", "X", "X < Y", "X > Y", "X < 3 && Y > 2", "X << 1", "Z >> 1", "X <= Y", "X >= Y", "X == Y", "(X < Y)", "(X, Y)", "X ? Y : Z",
           "X < Y ? 1 : 2", "sizeof(int) < 8", "'{'", "';'", "'\\''", "same<int>(3)", "same(X < Y)", "Pack<int, bool>::value", "Ints<1, 2>::value > 3", "TWICE(X)",
           "[] { return 1; }()", "[](int a, int b = 2) -> int { return a < b; }(1)", "int(X)", "int{ X }", "(int)X", "-X", "!X", "~X", "X /* ; } */", "X % 2", "Ints<X < Y>::value", "Ints<X << 1, 3>::value"]
RETURNS = ["void", "int", "bool", "Point", "const Point &", "Node *", "Pack<int, bool>", "const Pack<Pack<int>, int> &", "static int", "virtual int", "inline bool",
           "[[nodiscard]] int", "[[nodiscard]] static int", "decltype(X)", "unsigned long long", "struct Point", "enum Mode", "__attribute__((noinline)) int"]


class Members:
    """Miembros de clase al azar, todos válidos."""

    def __init__(self):
        self.n = 0

    def name(self):
        self.n += 1
        return random.choice(["value%d", "a%d", "_hidden%d", "class_%d", "final_%d", "tamaño%d"]) % self.n

    def field(self):
        kind = random.random()
        if kind < 0.35:  # varios en una declaración, con comparaciones
            one = lambda: self.name() + random.choice(["", " = " + random.choice(NUMBERS), "{ " + "1" + " }", "[2]", "[X < Y ? 1 : 2] = {}", "[2] = { 1, 2 }"])
            one_bit = lambda: self.name() + " : " + random.choice(["1", "X", "(X > 0 ? 2 : 1)"])
            make = one_bit if random.random() < 0.1 else one
            return random.choice(["int ", "long long ", "alignas(16) int ", "mutable int ", "static inline int "]) + ", ".join(make() for _ in range(random.randint(1, 4))) + ";"
        if kind < 0.5:
            return "int *%s = nullptr, &%s, %s = %s;" % (self.name(), "ref_" + self.name(), self.name(), random.choice(NUMBERS)) if random.random() < 0 else \
                "int *%s = nullptr, **%s{}, %s = %s;" % (self.name(), self.name(), self.name(), random.choice(NUMBERS))
        t = random.choice(TYPES)
        return "%s %s%s%s;" % (t, self.name(), random.choice(["", "", " [[maybe_unused]]"]), " = {}" if "const" in t.split() and "*" not in t else random.choice(["{}", " = {}"]))

    def parameter(self, default):
        t = random.choice(["int", "bool", "const Point &", "Pack<int, bool>", "Node *", "const Pack<int, Pack<int>> &", "int &&"])
        name = random.choice([self.name(), ""])
        if default:
            return "%s %s = %s" % (random.choice(["int", "bool"]), name, random.choice(NUMBERS))
        return (t + " " + name).strip()

    def method(self):
        n = random.randint(0, 3)
        first_default = random.randint(0, n)
        ps = ", ".join(self.parameter(i >= first_default) for i in range(n)) or random.choice(["", "void"])
        r = random.choice(RETURNS)
        body = "" if r == "void" else random.choice(["throw 1;", "if (X < Y) { throw ';'; } throw 2;", 'const char *s = "}"; throw s;'])
        q = "" if "static" in r else random.choice(["", " const", " const &", " &&"]) if "virtual" not in r else random.choice(["", " const"])
        q += random.choice(["", " noexcept", " noexcept(X < Y)"])
        end = random.choice([" { %s }" % body, " { %s };" % body, ";"]) if "constexpr" not in r and "inline" not in r and "decltype" not in r else " { %s }" % body
        if r == "int" and random.random() < 0.3:
            return "auto %s(%s)%s -> %s { throw 1; }" % (self.name(), ps, q, random.choice(["int", "Pack<int, bool>"]))
        return "%s %s(%s)%s%s" % (r, self.name(), ps, q, end)

    def other(self):
        a, b = self.name(), self.name()
        return random.choice([
            "template <class T, class U = Pack<T, int>> T %s(T a, U b) { return a; }" % a,
            "template <int N = (3 > 2), bool B = X == 1> int %s() { return N; }" % a,
            "template <class T> void %s(T t) requires (sizeof(T) > 1) {}" % a,
            "template <class T> void %s(T t) requires requires(T u) { u + 1; } {}" % a,
            "using T%s = Pack<int, bool>;" % a, "typedef int T%s, *P%s;" % (a, a), "enum E%s { V%s = X < Y, W%s };" % (a, a, a), "enum class E%s : int { A, B = 3 };" % a,
            "struct S%s { int inner = 1; void deep() {} } %s;" % (a, b), "struct S%s { int inner; };" % a, "union { int u%s; float f%s; };" % (a, a), "friend class F%s;" % a,
            "friend int fr%s(int a) { return a; }" % a, "static_assert(X < Y, \"a; } b\");", ";", "bool operator<(const Self &o) const { return X < Y; }" if random.random() < 0 else ";",
            "enum { L%s, M%s } %s = L%s;" % (a, a, b, a), "/* int no%s; */" % a, "// int no%s;" % a, "#if 0\n\tint no%s = 1; }\n#endif" % a,
            "#ifdef NOPE\n\tint no%s;\n#else\n\tint yes%s;\n#endif" % (a, a) if False else "", "[[Signal]] void sig%s(int a, const Point &b);" % self.n, "private: int p%s = 1; public:" % a,
            "protected:\n\tvoid q%s() {}\npublic:" % a, "public: public:"])

    def one(self):
        return random.choice([self.field, self.field, self.method, self.method, self.other])()

    def file(self):
        out = []
        for i in range(random.randint(1, 3)):
            name, members = "K%d" % i, [self.one() for _ in range(random.randint(1, 14))]
            special = ["%s() {}" % name, "%s(int a) : %s() {}" % (name, name), "~%s() override {}" % name, "bool operator<(const %s &o) const { return X < Y; }" % name,
                       "int operator()(int a) { return a; }", "explicit operator bool() const { return X > Y; }", "%s &operator=(const %s &) = default;" % (name, name),
                       "bool operator>(int a) const { return a > 1; }", "int operator[](int i) const { return i; }", "Node *operator->() { return nullptr; }"]
            for s in random.sample(special, random.randint(0, 5)):
                if not s.startswith("%s(int" % name) or "%s() {}" % name in members:
                    members.insert(random.randrange(len(members) + 1), s)
            is_class = random.random() < 0.8
            head = "%s %s%s%s : %s%s {" % ("class" if is_class else "struct", random.choice(["", "", "EXPORTED ", "[[maybe_unused]] ", "alignas(16) "]), name,
                                             random.choice(["", "", " final"]), "public " if is_class else "", random.choice(["Node", "godot::Node2D", "::godot::Node"]))
            text = "\n\t".join([head + ("\npublic:" if is_class else "")] + members) + "\n};"
            if random.random() < 0.3:
                text = "namespace %s {\n%s\n}" % (random.choice(["ns%d" % i, "ns%d::deep" % i, "ns%d::inline deep" % i]), text)
            out.append(text)
        return "#pragma once\n" + "\n\n".join(out) + "\n"


def clang_members(tree):
    """{clase: [(tipo, nombre, parámetros)]} de lo público que gdt debe ver."""
    out = {}

    def visit(node):
        for d in node.get("inner", []):
            if d["kind"] in ("NamespaceDecl", "LinkageSpecDecl"):
                visit(d)
            elif d["kind"] == "CXXRecordDecl" and re.fullmatch(r"K\d", d.get("name", "")) and d.get("completeDefinition"):
                members, access = [], "public" if d["tagUsed"] == "struct" else "private"
                for m in d.get("inner", []):
                    kind, name = m["kind"], m.get("name", "")
                    if kind == "AccessSpecDecl":
                        access = m["access"]
                    if access != "public" or m.get("isImplicit") or not name or name[0] == "_" or name.startswith("operator"):
                        continue
                    if kind == "CXXMethodDecl":
                        ps = [p.get("name", "") for p in m.get("inner", []) if p["kind"] == "ParmVarDecl"]
                        members.append(("SIGNAL" if name.startswith("sig") else "METHOD", name, [p or "arg%d" % i for i, p in enumerate(ps)]))
                    elif kind == "FunctionTemplateDecl":
                        members.append(("NOTE", name, []))
                    elif kind == "FieldDecl":
                        members.append(("PROPERTY", name, []))
                out[d["name"]] = sorted(members)

    visit(tree)
    return out


def gdt_members(generated):
    out = {c: [] for c in re.findall(r"register_(K\d)\(\)", generated)}
    for kind, cls, name, rest in re.findall(r"^\tGDT_(METHOD|SIGNAL|NOTE|PROPERTY)\(([\w:]+), ([^,)]+)(.*)$", generated, re.M):
        params = re.search(r", \{(.*?) \}", rest) if kind in ("METHOD", "SIGNAL") else None
        out[cls.split("::")[-1]].append((kind, name, re.findall(r'"(.*?)"', params.group(1)) if params else []))
    return {c: sorted(m) for c, m in out.items()}


def oracle(gdt, until):
    game, n, count, invalid = Game(gdt), 0, 0, 0
    prelude = game.dir + "/prelude.txt"
    with open(prelude, "w") as f:
        f.write(PRELUDE)
    while time.time() < until:
        code = Members().file()
        rc, err, out = game.run(code)
        p = subprocess.run(["clang++", "-std=c++20", "-w", "-fsyntax-only", "-Xclang", "-ast-dump=json", "-include", prelude, "-xc++", game.dir + "/cpp/a.hpp"],
                           capture_output=True, text=True, encoding="utf-8")
        if p.returncode:  # el generador se ha equivocado: no cuenta, pero no pueden ser muchos
            invalid += 1
            if os.environ.get("GDT_DEBUG"):
                print(p.stderr[:600])
            continue
        n += 1
        expected, got = clang_members(json.loads(p.stdout)), gdt_members(out)
        count += sum(map(len, expected.values()))
        if rc or expected != got:
            diff = "".join("  %s\n    solo clang: %s\n    solo gdt:   %s\n" % (c, [m for m in expected.get(c, []) if m not in got.get(c, [])], [m for m in got.get(c, []) if m not in expected.get(c, [])])
                           for c in sorted({*expected, *got}) if expected.get(c) != got.get(c))
            report("oracle", code, err + diff)
    if invalid > n:
        report("oracle", "", "el generador da casi todo inválido: %d de %d" % (invalid, n + invalid))
    return "%d archivos y %d miembros, igual que clang (%d descartados)" % (n, count, invalid)


if __name__ == "__main__":
    mode, binary, seconds = sys.argv[1], sys.argv[2], float(sys.argv[3])
    seed = int(sys.argv[4]) if len(sys.argv) > 4 else random.randrange(10**9)
    random.seed(seed)
    print("  ✅ %s: %s (semilla %d)" % (mode, {"fuzz": fuzz, "noise": noise, "oracle": oracle}[mode](binary, time.time() + seconds), seed))
