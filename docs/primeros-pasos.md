# Primeros pasos

## En tu PC

[Instala `gdt`](gdt.md#instalar) y crea el juego:

```bash
gdt new ../mi-juego && cd ../mi-juego
gdt build          # compila el C++; luego ábrelo con Godot 4.7, el oficial
```

## En GitHub

Crea el repositorio en GitHub, súbelo, y configura lo de abajo. Después:

1. **Actions → Build Export Templates**, solo si tu `[godot]`, `[build]` y `[cpp]` no coinciden con
   una configuración ya compilada aquí. [Cómo se reutilizan los templates](templates.md). Con todas las
   plataformas tarda alrededor de hora y media. Si falla una, repite solo esa con `solo`; las demás ya
   quedan publicadas.
   Si `godot_template` es tuyo y público, compílalos ahí: los minutos son gratis, las máquinas son el doble de grandes y
   sirven para todos tus juegos.
2. **`git tag v0.1.0 && git push origin v0.1.0`**, o *Actions → Export Game*. Unos minutos más.

Si te saltas el paso 1, el export falla en segundos y te lo dice.

## Permisos

No hace falta ningún token: todo va con el automático de GitHub Actions. En cada juego:

1. **Acceso a las [imágenes de Docker](imagenes.md)**, que son privadas: tu perfil → *Packages* → `godot-ci-build` y
   `godot-ci-export` → *Package settings → Manage Actions access* → añade el repo con rol **Read**. Si lo olvidas, los jobs
   mueren con `denied` nada más empezar. Si no son tuyas, pon otras en `[ci]` de `game.toml`.
2. Si publicas en Pages: *Settings → Pages → Source: GitHub Actions*.

## Secretos opcionales

| Secreto | Para |
|---|---|
| `BUTLER_API_KEY` | itch.io, con `[deploy] itch` |
| `ANDROID_KEYSTORE_BASE64`, `ANDROID_KEYSTORE_USER`, `ANDROID_KEYSTORE_PASSWORD` | Firmar Android con tu clave |
| `PLAY_SERVICE_ACCOUNT_JSON` | Google Play, con `[deploy] play` |
| `CI_REGISTRY_USER`, `CI_REGISTRY_TOKEN` | [Imágenes de Docker](imagenes.md#imágenes-privadas) que no están en ghcr.io |
| `GCP_SA_KEY` | Firebase Test Lab, con `[tests] firebase_project` |

## Los workflows

| | Dónde | Cuándo |
|---|---|---|
| Build CI Docker Images | `godot_ci_images` (privado) | Al cambiar herramientas. El digest se pega en [`.github/ci-images.json`](../.github/ci-images.json) |
| Build Export Templates | aquí o en el juego | Una vez por configuración. Los publica en un release de ese repo |
| Export Game | cada juego | En cada tag |

**¿Cuándo publica?** Con un tag `v*` (si `on_tag = true`), o a mano marcando *publicar*. Nunca
si fallan los tests.

Este repo es también un juego de prueba: lanzar aquí *Export Game* prueba el pipeline entero. En un repo
público, cualquiera con cuenta de GitHub puede descargar lo exportado mientras duren los *artifacts*.

### Dos herramientas de terminal

- `.github/scripts/analizar-modulos.sh [juego] [source-de-godot]` — qué módulos usa tu juego. Útil con
  `profile = "2d-minimal"`.
- `.github/scripts/auditar-pipeline.sh` — qué se va a romper primero y cuánto queda.
