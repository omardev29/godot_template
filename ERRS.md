# Error: zstd assembly cross-compile ARM64

## Síntoma

```
/usr/bin/ld: ... huf_decompress.c:(.text+0xfde1): undefined reference to `HUF_decompress4X2_usingDTable_internal_fast_asm_loop'
/usr/bin/ld: ... huf_decompress.c:(.text+0xfe36): undefined reference to `HUF_decompress4X1_usingDTable_internal_fast_asm_loop'
```

Ocurre en el job **Linux ARM64** (editor y templates) cuando se compila con `arch=arm64` usando el cross-compiler `g++-aarch64-linux-gnu`.

## Causa raíz

La biblioteca zstd embebida en Godot (`thirdparty/zstd/`) tiene código assembly optimizado para **x86_64 con BMI2** en `decompress/huf_decompress_amd64.S`. Este archivo provee las funciones `HUF_decompress4X1_usingDTable_internal_fast_asm_loop` y `HUF_decompress4X2_usingDTable_internal_fast_asm_loop`.

El `core/SCsub` de Godot ya protege la inclusión del `.S` con:
```python
if env["arch"] == "x86_64" and not env.msvc:
```

Sin embargo, el código C en `huf_decompress.c` referencia estos símbolos condicionalmente mediante la macro `ZSTD_ENABLE_ASM_X86_64_BMI2`, definida en `common/portability_macros.h`:

```c
#if !defined(ZSTD_DISABLE_ASM) &&                                     \
    ZSTD_ASM_SUPPORTED &&                                             \
    defined(__x86_64__) &&                                            \
    (DYNAMIC_BMI2 || defined(__BMI2__))
# define ZSTD_ENABLE_ASM_X86_64_BMI2 1
#else
# define ZSTD_ENABLE_ASM_X86_64_BMI2 0
#endif
```

En teoría, en ARM64:
- `__x86_64__` NO está definido → `ZSTD_ENABLE_ASM_X86_64_BMI2 = 0` → las referencias se compilan condicionalmente y NO deberían aparecer

Sin embargo, el error **sigue ocurriendo**, lo que indica que el preprocesador SÍ está evaluando `ZSTD_ENABLE_ASM_X86_64_BMI2` como 1, y por tanto el código C referencia las funciones assembly que no existen.

## Por qué `CCFLAGS="-DZSTD_DISABLE_ASM"` NO está funcionando

### Causa raíz: Godot 4 usa variables SCons en minúscula

En Godot 4, las variables de compilación personalizadas se definen en `SConstruct:348-349`:

```python
opts.Add("cppdefines", "Custom defines for the pre-processor")
opts.Add("ccflags", "Custom flags for both the C and C++ compilers")
```

Y se aplican en `SConstruct:628-629`:

```python
env.Append(CPPDEFINES=env.get("cppdefines", "").split())
env.Append(CCFLAGS=env.get("ccflags", "").split())
```

**El problema:** Cuando pasamos `CCFLAGS="-DZSTD_DISABLE_ASM"` en la línea de comandos (uppercase), SCons lo trata como un override de la variable de construcción nativa `CCFLAGS`. Pero Godot solo lee la variable **minúscula** `ccflags` (via `env.get("ccflags", "")`). Como nunca se definió `ccflags`, devuelve vacío, y el `-DZSTD_DISABLE_ASM` **nunca se agrega** a `CPPDEFINES` ni a `CCFLAGS`.

La asignación `CCFLAGS=...` (uppercase) sí afecta a `env['CCFLAGS']` directamente, pero:
1. Godot luego hace sus propios `env.Append(CCFLAGS=...)` que se mezclan con el valor del CLI
2. El `env_thirdparty` en `core/SCsub` se clona con `env.Clone()`, pero puede que el valor de `CCFLAGS` no se propague correctamente si hay múltiples transforms
3. `CCFLAGS` es para flags del compilador en general, no específicamente para defines

**La solución correcta es usar `cppdefines` (minúscula), que es la variable que Godot diseñó para este propósito:**

```bash
scons ... cppdefines=ZSTD_DISABLE_ASM ...
```

Godot hace `env.Append(CPPDEFINES=env.get("cppdefines", "").split())`, lo que resulta en `env['CPPDEFINES'] = ['ZSTD_DISABLE_ASM']`, y SCons lo traduce a `-DZSTD_DISABLE_ASM` en el compilador.

### Nota sobre guías externas

La guía de Raspberry Pi menciona `CCFLAGS="-march=armv8-a+fp+simd"` porque es para **Godot 3** (hace ~4 años), donde Godot no tenía el sistema de variables minúsculas. En Godot 4, el equivalente sería:

```bash
# Godot 3 (guía Raspberry Pi)
scons ... CCFLAGS="-march=armv8-a+fp+simd" ...

# Godot 4 (equivalente correcto)
scons ... ccflags="-march=armv8-a+fp+simd" ...
```

### Confirmación de que el código tiene los guards correctos

El código de `huf_decompress.c` SÍ tiene los guards preprocesador:

```
Line 714: #if ZSTD_ENABLE_ASM_X86_64_BMI2
Line 906: # if ZSTD_ENABLE_ASM_X86_64_BMI2
Line 916: #if ZSTD_ENABLE_ASM_X86_64_BMI2 && defined(__BMI2__)
Line 1517: #if ZSTD_ENABLE_ASM_X86_64_BMI2
Line 1728: # if ZSTD_ENABLE_ASM_X86_64_BMI2
Line 1738: #if ZSTD_ENABLE_ASM_X86_64_BMI2 && defined(__BMI2__)
```

Si `ZSTD_DISABLE_ASM` se define correctamente via `cppdefines`, `ZSTD_ENABLE_ASM_X86_64_BMI2` será 0 en ARM64 y las referencias desaparecerán. El problema es que no está llegando al preprocesador por usar la variable equivocada.

## Soluciones alternativas (ordenadas por preferencia)

### A. [RECOMENDADA] Usar `cppdefines` (minúscula) de Godot 4

En los comandos SCons de ARM64 en ambos workflows, cambiar:

```yaml
CCFLAGS="-DZSTD_DISABLE_ASM"
```

por:

```yaml
cppdefines=ZSTD_DISABLE_ASM
```

Godot hace `env.Append(CPPDEFINES=env.get("cppdefines", "").split())` en `SConstruct:628`, que traduce `cppdefines=ZSTD_DISABLE_ASM` a `env['CPPDEFINES'] = ['ZSTD_DISABLE_ASM']` y SCons a `-DZSTD_DISABLE_ASM` en el compilador.

Esta es la vía oficial que Godot 4 diseñó para defines personalizados. La usa el propio Godot para `ZSTD_STATIC_LINKING_ONLY` (`core/SCsub:160`).

### B. Agregar CPPDEFINES en custom.py condicionalmente

En `custom.py`, usar `env` para añadir el define cuando se compila para ARM64:

```python
import sys
if "arm64" in sys.argv:
    env.Append(CPPDEFINES=["ZSTD_DISABLE_ASM"])
```

Esto asegura que el define siempre esté presente en cualquier compilación ARM64.

### C. Usar builtin_zstd=no + libzstd-dev del sistema

Instalar `libzstd-dev:arm64` y pasar `builtin_zstd=no`:

```yaml
- name: Install ARM64 zstd
  run: sudo apt-get install -qqq libzstd-dev:arm64

- name: Build ARM64
  run: |
    scons ... builtin_zstd=no ...
```

Desventaja: la versión de zstd del sistema podría ser incompatible con la que espera Godot. Además en Windows ARM64 no hay `libzstd-dev`.

### D. Separar x86_64 y ARM64 en jobs distintos

Actualmente Linux x86_64 y ARM64 comparten el mismo runner (`build-templates-linux` en `build_templates.yml`; `build-linux` y `build-linux-arm64` ya están separados en `build_engine.yml`). Separarlos en jobs independientes evita contaminación de cache:

```yaml
build-templates-linux-x86_64:
  runs-on: ubuntu-latest
  ...

build-templates-linux-arm64:
  runs-on: ubuntu-latest
  ...
```

Esto es más costoso (2 runners en lugar de 1) pero elimina el problema de raíz si es causado por artifactos stale.

### E. Patch del source de zstd en el workflow

Agregar un `sed` en el workflow para forzar el define directo en `portability_macros.h`:

```yaml
- name: Disable zstd asm for ARM64
  run: |
    sed -i '1i#define ZSTD_DISABLE_ASM 1' godot/thirdparty/zstd/common/portability_macros.h
```

Esto es bruto pero efectivo.

## Recomendación

Probar primero **opción A** (`cppdefines` minúscula). Si no funciona, **opción B** (custom.py con `env.Append`). Si persiste, **opción E** (sed patch) para confirmar que es un problema de preprocesador.

La causa más probable y confirmada: Godot 4 espera variables minúsculas (`ccflags`, `cppdefines`), no las SCons nativas (`CCFLAGS`, `CPPDEFINES`). Al usar `CCFLAGS` mayúscula, el define nunca entra al sistema de build de Godot.
