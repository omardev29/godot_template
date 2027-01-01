# Bugs de terceros que este pipeline parchea

Registro de defectos que **no son de este proyecto** pero que rompen el build, y de los
parches que aplicamos para sortearlos. Cada entrada dice de quién es el bug, dónde está,
dónde aplicamos el arreglo y cómo saber si sigue haciendo falta.

**Por qué existe este fichero.** Los parches se aplican automáticamente en cada build, así
que son invisibles. Dentro de seis meses, cuando alguien vea un `sed` raro sobre el source
de Godot, tiene que poder averiguar en treinta segundos si sigue siendo necesario o si
upstream ya lo arregló. Sin esto, o se queda para siempre por miedo a tocarlo, o se quita
sin saber qué rompía.

**Esto no documenta nuestros propios errores.** Los fallos del pipeline y las trampas de
diseño están comentados en los propios workflows.

---

## Dónde se aplican los parches

| Script | Cuándo corre | Cubre |
|---|---|---|
| `.github/scripts/patch-godot-source.sh` | En la **composite action** `fetch-godot-source`, o sea en **todos los jobs** | Parches necesarios en cualquier plataforma |
| Paso inline en el job de Linux | `Fix wayland-scanner DTD validation` | XML de wayland-protocols |

El script avisa con `::warning::` si no encuentra el ancla, en vez de fallar en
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

## E7 — `--import` aborta si descubre una GDExtension

| | |
|---|---|
| **De quién** | **Godot** 4.7 y 4.8, al cerrarse el editor |
| **Nos rompió** | La primera importación de un proyecto con C++: exit 134 (`SIGABRT`) tras importar bien |
| **Lo arreglamos en** | `gdt` y el paso *Registrar la extension* de `export.yml` |

Si `.godot/extension_list.cfg` no existe, el editor encuentra la extensión durante el escaneo,
la carga sobre la marcha y aborta al salir. Con la extensión ya en la lista antes de arrancar,
sale con 0. En CI `.godot/` nunca existe, así que pasaría siempre.

**Cómo saber si sigue haciendo falta**: borra `.godot/` en un juego con C++ y lanza
`godot --headless --import; echo $?`. Lo cubre `tools/gdt/pruebas/probar.sh`.

**Queda una versión intermitente**, incluso con la extensión en la lista: `Parameter "singleton" is null.
at: is_cmdline_mode` y exit 134 al cerrarse, después de importar. Pasa con el editor oficial y con el nuestro. No
estropea nada, así que `export.yml` y las pruebas lo reintentan.

En 4.8 no está arreglado, aunque no lo hemos visto: 0 fallos en 360 importaciones (en 4.7, 0 en 280 con los mismos
proyectos, así que repetir no demuestra nada). `EditorNode::is_cmdline_mode()` y quien la llama, `EditorHelp::load_script_doc_cache()`,
son idénticos en las dos versiones. Por eso siguen los reintentos. Sin la extensión en la lista, aborta **siempre**, también en 4.8.

---

## Cosas que NO parcheamos pero conviene conocer

No son bugs — son comportamientos de Godot que sorprenden y que ya nos costaron tiempo.

| Comportamiento | Dónde | Consecuencia |
|---|---|---|
| `disabled_build_options` del `.gdbuild` **pisa a la CLI** | `SConstruct:658` (`env[c] = dbo[c]`, después de `opts.Update`) | Invierte la jerarquía que uno esperaría |
| `production=yes` reescribe `lto`, `debug_symbols` y `use_static_cpp` desde `ARGUMENTS` | `SConstruct:674-680` | Lo que ponga `custom.py` para esas tres es decorativo |
| iOS exige `app_store_team_id` aunque uses `export_project_only` | `editor_export_platform_apple_embedded.cpp:1674`, ~440 líneas **antes** del `return OK` de :2115 | `export.yml` inyecta un placeholder |
| `libtool: warning duplicate member name` en iOS/macOS | Godot tiene **55** ficheros `register_types.cpp` | Cosmético: un `.a` admite nombres duplicados y el enlazador resuelve por símbolo |
| `-Wordered-compare-function-pointers` en GDScript | `core/typedefs.h:196` (`Comparator<T>` ordena punteros a función con `<`) | UB formal, funciona en todos los compiladores reales |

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
