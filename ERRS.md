# ERRS.md — bugs de terceros que este pipeline parchea

Registro de defectos que **no son de este proyecto** pero que rompen el build, y de los
parches que aplicamos para sortearlos. Cada entrada dice de quién es el bug, dónde está,
dónde aplicamos el arreglo y cómo saber si sigue haciendo falta.

**Por qué existe este fichero.** Los parches se aplican automáticamente en cada build, así
que son invisibles. Dentro de seis meses, cuando alguien vea un `sed` raro sobre el source
de Godot, tiene que poder averiguar en treinta segundos si sigue siendo necesario o si
upstream ya lo arregló. Sin esto, o se queda para siempre por miedo a tocarlo, o se quita
sin saber qué rompía.

**Esto no documenta nuestros propios errores.** Los fallos del pipeline y las trampas de
diseño están en `AGENT.md`.

---

## Dónde se aplican los parches

| Script | Cuándo corre | Cubre |
|---|---|---|
| `.github/scripts/patch-godot-source.sh` | En la **composite action** `fetch-godot-source`, o sea en **los 8 jobs** | Parches necesarios en cualquier plataforma |
| `.github/scripts/patch-bsd-source.sh` | Dentro de la VM, en los jobs de FreeBSD y OpenBSD | Parches específicos de BSD |
| Paso inline en el job de Linux | `Fix wayland-scanner DTD validation` | XML de wayland-protocols |

Ambos scripts avisan con `::warning::` si no encuentran el ancla, en vez de fallar en
silencio. **Si ves ese aviso, ven aquí antes de tocar nada**: significa que el source
cambió y el parche puede haber dejado de cubrir lo que cubría.

---

## E1 — `r128.h`: restricción de asm inline que rompe el enlace con LTO

| | |
|---|---|
| **De quién** | Terceros, **dos niveles arriba**: [fahickman/r128](https://github.com/fahickman/r128), vendorizado por Godot **sin modificar** (`thirdparty/README.md` no lista `Modifications` para él) |
| **Dónde** | `thirdparty/misc/r128.h:820` (`divq`, x86_64) y `:696` (`divl`, i386) |
| **Lo arreglamos en** | `.github/scripts/patch-godot-source.sh`, llamado desde la composite action |
| **Nos rompió** | Android `x86_64`, al enlazar. `arm64` y `armeabi-v7a` sí compilaron |

El código es:

```c
__asm("divq %4" : "=a"(q), "=d"(r) : "a"(nlo), "d"(nhi), "X"(d));
                                                         ^^^
```

La restricción `"X"` significa literalmente *"cualquier operando"* — **inmediatos
incluidos**. Pero `divq` solo acepta registro o memoria (`r/m64`); no existe una forma con
inmediato.

Sin LTO el divisor es un valor de runtime y va a registro. **Con LTO la propagación de
constantes puede plegarlo a literal**, `"X"` lo acepta, y el ensamblador recibe:

```
ld.lld: error: ld-temp.o <inline asm>:1:7: invalid operand for instruction
        divq $-4611686018427387904
```

**El parche**: `"X"` → `"rm"` (registro o memoria), que es exactamente lo que la
instrucción admite. Es una **corrección**, no un apaño: le dice al compilador la verdad
sobre el operando. Sin LTO genera el mismo código que antes.

**Precedente**: el bug idéntico en OpenSSL —
[openssl/openssl#895](https://github.com/openssl/openssl/issues/895), *"Wrong constraint in
assembler code"*— con la restricción `"g"` (igual de permisiva). **El arreglo aceptado allí
fue el mismo: cambiar a `"rm"`.**

> **Es dependiente de la entrada.** Le tocó a Android x86_64 y no a Windows, con el mismo
> clang y el mismo `lto=full`, según si el optimizador consigue plegar ese divisor. Por eso
> el parche va en la composite action —por la que pasan los 8 jobs— y no en el job de
> Android: dejarlo ahí sería esperar a que le toque a otro.

**Upstream**: r128 lleva años sin tocarse. Una PR allí es lo correcto a largo plazo pero no
hay que contar con que se mergee. Godot tampoco modifica `thirdparty/` salvo necesidad.

**Cómo saber si sigue haciendo falta**: `grep '"X"(d)' godot/thirdparty/misc/r128.h`. Si no
aparece, lo arreglaron y el script te avisará.

---

## E2 — `platform_config.h`: header de C++ incluido desde ficheros C (BSD)

| | |
|---|---|
| **De quién** | **Godot**, código propio (`platform/linuxbsd/platform_config.h` lleva su cabecera de copyright) |
| **Dónde** | `platform/linuxbsd/platform_config.h:38` |
| **Lo arreglamos en** | `.github/scripts/patch-bsd-source.sh`, parche 1 |
| **Nos rompió** | FreeBSD **y** OpenBSD, compilando `thirdparty/mbedtls/library/aes.c` |
| **Upstream** | [godotengine/godot#110606](https://github.com/godotengine/godot/issues/110606) — reportado, introducido por el commit `01fc9ae` |

Las dos ramas del header no son simétricas:

```c
#ifdef __linux__
#include <alloca.h>           // header de C  → válido en .c y .cpp
#endif
#if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
#include <cstdlib> // alloca  // header de C++ → NO existe en C
```

`godot_module_mbedtls_config.h:34` incluye `platform_config.h`, así que **cualquier `.c` de
mbedtls** lo arrastra:

```
platform/linuxbsd/platform_config.h:38:10: fatal error: 'cstdlib' file not found
```

En Linux no se ve nunca porque toma la otra rama.

**El parche**: `<cstdlib>` → `<stdlib.h>`, válido en C y en C++. De hecho es **más
correcto** que la alternativa: `alloca()` **no es función estándar de C**, así que quien la
declara en BSD es `<stdlib.h>`, no `<cstdlib>`.

> El parche propuesto en el issue upstream envuelve el include en `#ifdef __cplusplus`. Si
> haces la PR, usa esa forma para alinearte con lo ya discutido allí.

**Por qué sobrevive upstream**: los ports de FreeBSD usan mbedtls del sistema, así que no
compilan los `.c` bundleados y no lo pisan.

---

## E3 — `quick_exit()` no existe en OpenBSD

| | |
|---|---|
| **De quién** | **Godot**, código propio |
| **Dónde** | `platform/linuxbsd/x11/detect_prime_x11.cpp` (**7** ocurrencias; el log mostraba 6 errores porque clang para de reportar) y `platform/linuxbsd/wayland/detect_prime_egl.cpp` |
| **Lo arreglamos en** | `.github/scripts/patch-bsd-source.sh`, parche 2 — **solo en OpenBSD** |
| **Nos rompió** | OpenBSD |

`quick_exit()` y `at_quick_exit()` son de C11 y **la libc de OpenBSD nunca los implementó**.
FreeBSD sí los tiene, por eso el parche está condicionado con `uname`.

```
detect_prime_x11.cpp:74:2: error: use of undeclared identifier 'quick_exit'
```

**El parche**: `quick_exit(` → `_exit(`. No es un apaño — ese código corre **dentro de un
proceso hijo forkeado**, y el propio source lo dice:

```cpp
// Runs inside a child. Exiting will not quit the engine.
```

Para salir de un hijo sin ejecutar handlers de `atexit`, `_exit()` es **la forma canónica
en POSIX**. `<unistd.h>` ya está incluido en ambos ficheros. Verificado que `at_quick_exit`
no aparece en ningún sitio del árbol, así que la sustitución de cadena es segura.

---

## E4 — embree: `cpu_set_t` es de glibc, no existe en BSD

| | |
|---|---|
| **De quién** | Terceros: [embree](https://github.com/embree/embree) (Intel), vendorizado por Godot |
| **Dónde** | `thirdparty/embree/common/sys/sysinfo.cpp:675` (la guarda) y `:698` (el uso) |
| **Lo arreglamos en** | `.github/scripts/patch-bsd-source.sh`, parche 3 |
| **Nos rompió** | OpenBSD. FreeBSD habría caído igual (usa `cpuset_t`, otro nombre), pero moría antes en E2 |

La función que cuenta CPUs elige camino así:

```cpp
#if defined(__MACOSX__) || defined(__ANDROID__)
    nThreads = sysconf(_SC_NPROCESSORS_ONLN);   // POSIX, portable
#elif defined(__EMSCRIPTEN__)
    ...
#else
    cpu_set_t set;                              // glibc/Linux SOLO
    pthread_getaffinity_np(pthread_self(), sizeof(set), &set);
#endif
```

La rama `#else` da por hecho glibc. Los BSD caen ahí:

```
sysinfo.cpp:698:5: error: unknown type name 'cpu_set_t'
```

OpenBSD no tiene ese tipo; FreeBSD usa `cpuset_t`, con otro nombre. **El parche** mete los
tres BSD en la primera rama, que ya usa `sysconf(_SC_NPROCESSORS_ONLN)` — POSIX y válido en
ambos. Es exactamente lo que ya hacen macOS y Android.

> Este es el único parche que necesita **marcador de idempotencia**: la cadena nueva
> *contiene* a la vieja (se añaden plataformas al mismo `#if`), así que "¿sigue estando la
> vieja?" no distingue entre sin parchear y ya parcheado. Sin el marcador, una segunda
> pasada duplicaría las condiciones.

Se compila porque el módulo `raycast` sigue activo: el build profile desactiva
`godot_physics_3d`, `jolt_physics`, `msdfgen` y `openxr`, pero **no** `raycast`.

---

## E4b — embree: `min`/`max` ambiguos con `long` en OpenBSD

| | |
|---|---|
| **De quién** | Terceros: [embree](https://github.com/embree/embree) (Intel), vendorizado por Godot |
| **Dónde** | `thirdparty/embree/common/math/emath.h:256` y `:276` (las guardas) |
| **Lo arreglamos en** | `.github/scripts/patch-bsd-source.sh`, parche 4 — **solo en OpenBSD** |
| **Nos rompió** | OpenBSD, compilando `kernels/common/rtcore_builder.cpp` |

```
range.h:45:23: error: call to 'max' is ambiguous
   45 |   return range (max(_begin,r._begin),min(_end,r._end));
```

`emath.h` declara sobrecargas de `min`/`max` para `int`, `unsigned`, `int64_t`, `float`,
`double` y `size_t`. Con `range<ssize_t>` —o sea `long`— la llamada tiene que resolverse
contra esa lista.

**Y aquí está el porqué de que FreeBSD sí compilara:**

| Plataforma | `int64_t` es… | `max(long, long)` |
|---|---|---|
| Linux / glibc LP64 | `long` | ✅ casa exacto con `max(int64_t,int64_t)` |
| **FreeBSD** LP64 | `long` | ✅ igual — **por eso compiló** |
| **OpenBSD** | `long long` | ❌ ningún candidato exacto → **ambiguo** |
| Emscripten wasm32 | `long long` | ❌ mismo problema |

**Lo bueno: embree ya tiene el arreglo**, solo que guardado para Emscripten, que sufre
exactamente lo mismo:

```cpp
#if defined(__EMSCRIPTEN__)
  __forceinline long min(long a, long b) { return a<b ? a:b; }
#endif
```

**El parche** añade OpenBSD a esa guarda. Usamos el mecanismo que el propio embree creó
para este caso en vez de inventar uno. Verificado que esa línea exacta aparece **solo 2
veces** en el fichero, y ambas guardan justamente las sobrecargas de `long` que faltan.

Lleva marcador de idempotencia por el mismo motivo que E4: la cadena nueva contiene a la
vieja.

---

## E5 — wayland-protocols: atributo `deprecated-since` que el DTD del sistema no conoce

| | |
|---|---|
| **De quién** | Desajuste entre los XML bundleados de Godot y el `wayland-scanner` de la distro |
| **Dónde** | `godot/thirdparty/wayland/**.xml` y `godot/thirdparty/wayland-protocols/**.xml` |
| **Lo arreglamos en** | Paso `Fix wayland-scanner DTD validation` del job de Linux |
| **Nos rompió** | Linux, con miles de `validity error` |

El `wayland-scanner` del sistema valida los XML contra su DTD. Los protocolos bundleados en
Godot usan el atributo `deprecated-since`, que el DTD de la distro no declara. El atributo
es **solo metadato de documentación**: quitarlo no cambia el código generado.

---

## Cosas que NO parcheamos pero conviene conocer

No son bugs — son comportamientos de Godot que sorprenden y que ya nos costaron tiempo.

| Comportamiento | Dónde | Consecuencia |
|---|---|---|
| `use_llvm=no` de la CLI se **ignora** si el `CXX` detectado contiene "clang" | `platform/linuxbsd/detect.py:120-122` | En FreeBSD los binarios salen con sufijo `.llvm` y en OpenBSD no (pasa `CXX=c++`). El renombrado lo tolera con un glob |
| `disabled_build_options` del `.gdbuild` **pisa a la CLI** | `SConstruct:658` (`env[c] = dbo[c]`, después de `opts.Update`) | Invierte la jerarquía que uno esperaría |
| `production=yes` reescribe `lto`, `debug_symbols` y `use_static_cpp` desde `ARGUMENTS` | `SConstruct:674-680` | Lo que ponga `custom.py` para esas tres es decorativo |
| iOS exige `app_store_team_id` aunque uses `export_project_only` | `editor_export_platform_apple_embedded.cpp:1674`, ~440 líneas **antes** del `return OK` de :2115 | `export.yml` inyecta un placeholder |
| `libtool: warning duplicate member name` en iOS/macOS | Godot tiene **55** ficheros `register_types.cpp` | Cosmético: un `.a` admite nombres duplicados y el enlazador resuelve por símbolo |
| `-Wordered-compare-function-pointers` en GDScript | `core/typedefs.h:196` (`Comparator<T>` ordena punteros a función con `<`) | UB formal, funciona en todos los compiladores reales |
| `ld: warning: strcpy() is almost always misused` | Enlazador de **OpenBSD**, al enlazar el binario final | Política de seguridad de la distro: avisa siempre que se referencia `strcpy`, `strcat`, `wcscpy` o `rand`, sin mirar cómo se usan. Vienen de ICU, minizip y FSR2 |

---

## Al subir de versión de Godot

Los parches están anclados a cadenas concretas del source. Si una cambia, el script avisa y
**no falla**, porque un parche cosmético no debe tumbar un build de horas. Eso significa que
la comprobación real es leer los avisos.

Orden recomendado:

1. Lanzar `build_templates.yml` y buscar los `::warning::No se encontro ...`.
2. Por cada uno, comprobar aquí si el bug sigue existiendo en la versión nueva.
3. Si upstream lo arregló, **borrar la entrada de este fichero y el parche del script**.
   Un parche que ya no hace nada es peor que ninguno: da falsa sensación de cobertura.
4. Si sigue, actualizar el ancla.
