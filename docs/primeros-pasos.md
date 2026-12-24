# Primeros pasos

## En tu PC

[Instala `gdt`](gdt.md#instalar) y crea el juego:

```bash
gdt new ../mi-juego && cd ../mi-juego
gdt build          # compila el C++; luego ábrelo con el editor de godot_custom
```

## En GitHub

Crea el repositorio en GitHub, súbelo, y configura lo de abajo. Después:

1. **Actions → Build Export Templates**, solo si tu `[godot]`, `[build]` y `[cpp]` no coinciden con
   una configuración ya compilada. [Los templates se comparten](templates.md) entre todos tus juegos. Con todas las
   plataformas tarda alrededor de hora y media. Si falla una, repite solo esa con `solo`; las demás ya
   quedan publicadas.
   Si este repo es público, compílalos aquí: los minutos son gratis y las máquinas, el doble de grandes.
2. **`git tag v0.1.0 && git push origin v0.1.0`**, o *Actions → Export Game*. Unos minutos más.

Si te saltas el paso 1, el export falla en segundos y te lo dice.

## Permisos

**Este repo puede ser público; `godot_custom` no, nunca.** Allí van el source parcheado y los
templates, con las claves de Godot Secure en claro.

Un **token fine-grained** (*GitHub → Settings → Developer settings*) sobre **`godot_custom`** con
**Contents: Read and write**, guardado como secreto `GODOT_CUSTOM_TOKEN` aquí. Escribe los templates y
los lee al exportar. Caduca como mucho al año.

En cada juego:

1. El secreto **`GODOT_CUSTOM_TOKEN`**. Con *Read-only* basta si el juego no compila sus propios templates.
2. Acceso a las imágenes: tu perfil → *Packages* → `godot-ci-build` y `godot-ci-export` → *Package
   settings → Manage Actions access* → añade el repo con rol **Read**. Si lo olvidas, los jobs mueren
   con `denied` nada más empezar.
3. Si publicas en Pages: *Settings → Pages → Source: GitHub Actions*.

## Secretos opcionales

| Secreto | Para |
|---|---|
| `BUTLER_API_KEY` | itch.io, con `[deploy] itch` |
| `ANDROID_KEYSTORE_BASE64`, `ANDROID_KEYSTORE_USER`, `ANDROID_KEYSTORE_PASSWORD` | Firmar Android con tu clave |
| `PLAY_SERVICE_ACCOUNT_JSON` | Google Play, con `[deploy] play` |
| `GCP_SA_KEY` | Firebase Test Lab, con `[tests] firebase_proyecto` |

## Los workflows

| | Dónde | Cuándo |
|---|---|---|
| Build CI Docker Images | `godot_ci_images` | Al cambiar herramientas. El digest se pega en [`.github/ci-images.json`](../.github/ci-images.json) |
| Build Custom Godot Engine | `godot_custom` | Una vez por versión de Godot (~95 min). **Relanzarlo invalida todos los templates**: las claves de Godot Secure son nuevas |
| Build Export Templates | aquí o en el juego | Una vez por configuración. Los publica en `godot_custom` |
| Export Game | cada juego | En cada tag |

**¿Cuándo publica?** Con un tag `v*` (si `al_hacer_tag = true`), o a mano marcando *publicar*. Nunca
si fallan los tests.

Este repo es también un juego de prueba: lanzar aquí *Export Game* prueba el pipeline entero. Si es
público, al acabar borra los juegos exportados, porque cualquiera podría descargarlos.

### Dos herramientas de terminal

- `.github/scripts/analizar-modulos.sh [juego] [source-de-godot]` — qué módulos usa tu juego. Útil con
  `perfil = "2d-minimo"`.
- `.github/scripts/auditar-pipeline.sh` — qué se va a romper primero y cuánto queda.
