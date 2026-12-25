# `game.toml`

Está comentado línea a línea. Lo esencial:

```toml
[build]
profile  = "2d"                         # "2d" | "2d-minimal" | "3d"

[export]
platforms = ["windows", "linux", "web"]

[deploy]
itch = "omardev29/mi-juego"
```

- **Una clave mal escrita es un error**, con sugerencia. Para comprobarlo en local, en la raíz del juego:
  `python3 ../godot_template/.github/scripts/config.py validate`
- **`export_presets.cfg` sigue siendo tuyo**: lo editas en Godot. Al exportar, la CI le aplica encima
  lo que diga `game.toml`. Para pisar cualquier otra opción: `[presets.Web]`.
- **`profile = "2d"` no lleva 3D.** Si usas `Node3D`, `Camera3D` o `WorldEnvironment` (el *glow* de un
  juego 2D), la validación falla y te pide `"3d"`: sin eso el nodo desaparece del juego exportado sin
  dar error. El editor siempre lleva 3D, así que ahí no lo notarías.
- **El motor va por hash.** La configuración da un código (`templates-4.7-stable-afd49ccc`) y el
  export exige justo ese. Nunca exportas con un motor al que le falte algo, y los juegos con la misma
  configuración comparten templates. [Cómo reutilizarlos](templates.md).
- **Recortar más:** un [`.gdbuild`](templates.md#el-gdbuild) hecho con el editor quita del motor las clases que no
  usas. Cada export comprueba que no quita ninguna que uses, también desde C++.

Versión del juego: un tag `v1.2.3` la escribe en Windows, macOS, iOS y Android (`version/code` 10203).
