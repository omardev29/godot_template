# Export templates: qué son y cómo se reutilizan

Un juego exportado es **el motor compilado** (el *export template*) más tus escenas y tu código. El motor tarda
alrededor de hora y media en compilarse para todas las plataformas; exportar, unos minutos. Por eso los templates se
compilan una vez, se guardan, y todos los juegos con la misma configuración usan los mismos.

## Dónde están

En los *releases* de **`godot_custom`**, que es privado siempre: llevan las claves de Godot Secure. En
`godot_template` no hay ninguno.

```
godot_custom → Releases
  engine-4.7-stable                  el editor y el código del motor
  templates-4.7-stable-2673d072      los templates de una configuración
     game.toml                         la que los generó, para saber qué es
     linux_release.x86_64.template.zip
     web_dlink_nothreads_release.zip.template.zip
     ...                               uno por plataforma
```

El final del nombre es el **código de configuración**: un hash de todo lo que cambia el motor. No tienes que
apuntarlo en ningún sitio, porque sale de tu `game.toml`. Para verlo, en la raíz del juego:

```bash
python3 ../godot_template/.github/scripts/config.py validar
# ✅ game.toml correcto · perfil 2d · Godot 4.7-stable · configuración 2673d072
```

## Qué se puede reutilizar

**Dos juegos con el mismo código usan los mismos templates.** No hay que hacer nada para compartirlos.

| Cambia el código (motor distinto) | No lo cambia (se reutiliza) |
|---|---|
| `[godot] version` | Nombre, versión, iconos, identificadores |
| `[build] perfil`: `2d`, `2d-minimo` o `3d` | Tus escenas, scripts, imágenes y sonidos |
| `modulos`, `quitar_modulos`, `optimizar`, `lto`, `[build.opciones]` | Tu C++, y sus `definiciones` o `estandar` |
| El contenido del `.gdbuild` | `[export] plataformas`, salvo lo de Web de abajo |
| El renderer de `project.godot`: *Compatibility*, o *Forward+* / *Mobile* | Las arquitecturas de Android: siempre se compilan las cuatro |
| Usar C++ **y** exportar a Web a la vez, o no | `export_presets.cfg`, `[tests]` y `[deploy]` |

Ejemplos, con lo que da cada uno hoy:

| Configuración | Código |
|---|---|
| Un juego de `gdt new`, sin tocar nada | `2673d072`, el mismo que este repo |
| Ese, con otro nombre, otro icono y sin Android | `2673d072` |
| Ese, sin C++ o sin Web en `plataformas` | `332954cb` |
| Con *Forward+* | `59e959a5` |
| `perfil = "2d-minimo"` | `cbd7e9f0` |
| `perfil = "3d"` | `17b47b7f` |
| `perfil = "3d"` con *Forward+* | `ee2006fa` |

Lo de Web: para cargar C++, el motor de Web se compila de otra forma, y hoy eso cambia el código de **todas** las
plataformas. Si haces un juego en C++ solo para PC, deja `"web"` en `plataformas` y reutilizarás los normales.

**Para reutilizar al máximo, deja `[build]` como viene.** Con `2d` y `3d` cubres casi todo. Cada módulo que quites o
pongas en un juego es otra hora y media de compilación que solo le sirve a él.

### ¿Qué perfil?

| | Lleva | Para |
|---|---|---|
| `2d` (el normal) | Todas las clases 2D y los módulos habituales. Sin 3D | Cualquier juego 2D |
| `3d` | El motor entero, menos XR, C# y poco más | 3D, o 2D con `WorldEnvironment` (*glow*) |
| `2d-minimo` | Lo justo para arrancar. Enciendes a mano lo que uses en `modulos` | Cuando el tamaño importa mucho, normalmente en Web |

## El `.gdbuild`

Es un archivo que genera el editor de Godot y dice **qué clases quitar del motor** para que pese menos. Es JSON:

```json
{
	"type": "build_profile",
	"disabled_build_options": { "disable_3d": true },
	"disabled_classes": ["AnimatedSprite2D", "Camera2D", "Timer"]
}
```

1. En el editor: *Proyecto → Herramientas → Editor de configuración de compilación del motor*.
2. *Detectar desde el proyecto* marca lo que no usas. Repásalo: no ve las clases que creas por su nombre.
3. Guárdalo en la raíz, por ejemplo `perfil.gdbuild`, y ponlo en `game.toml`: `[build] gdbuild = "perfil.gdbuild"`.

**Es lo que menos se reutiliza**, porque está hecho a medida de un juego. Dos juegos solo comparten si el archivo dice
lo mismo (el formato y los espacios dan igual). Y si más adelante añades un `Timer` que el perfil quitaba, tendrás que
sacarlo de la lista y volver a compilar. Déjalo para el final, cuando el juego esté casi acabado, y solo si el tamaño
importa.

Al exportar se comprueba que el perfil no quita ninguna clase que uses, tampoco desde C++. Sin esa comprobación, el
nodo desaparecería del juego sin dar ningún error. Las que crees por un nombre calculado, decláralas en
`clases_dinamicas`.

## Paso a paso

### Un juego nuevo con una configuración que ya existe

1. `gdt new ../mi-juego`, lo subes a GitHub y pones el secreto `GODOT_CUSTOM_TOKEN`. Aquí basta con que pueda **leer**
   `godot_custom`.
2. *Actions → Export Game*, o un tag `v0.1.0`.

Nada más. El export calcula el código, comprueba en segundos que los templates están y descarga solo los de tus
plataformas.

### Una configuración nueva

Si faltan, el export para enseguida y dice cuáles:

```
Faltan templates para la configuracion actual de game.toml (templates-4.7-stable-17b47b7f): linux_release.x86_64 ...
Lanza 'Build Export Templates' (con 'solo' si falta una plataforma) y repite.
```

Compílalos una vez, en uno de estos dos sitios. Da igual cuál: acaban en el mismo release y sirven para todos.

| | Cómo | Cuándo |
|---|---|---|
| **En `godot_template`** | Crea una rama, por ejemplo `motor-3d`. Pon ahí el mismo `[godot]`, `[build]` y `[cpp]` del juego, y el mismo renderer en `project.godot`. Comprueba que sale **el mismo código**. *Actions → Build Export Templates → Run workflow*, eligiendo esa rama | Lo normal si este repo es público: los minutos son gratis. No hace falta fusionar la rama |
| **En el juego** | *Actions → Build Export Templates* | Con un `.gdbuild`, que se comprueba contra las escenas de ese juego. Gasta los minutos del juego |

Aquí el token necesita **leer y escribir** en `godot_custom`.

### Falta una plataforma, o ha fallado

*Build Export Templates* con `solo` = `android`, por ejemplo. Se suma a las que ya hay, sin repetir las demás.

### Volver a una configuración anterior

Deshaz el cambio en `game.toml`. El código vuelve a ser el de antes y sus templates siguen ahí.

## Cuándo dejan de valer

- **Al relanzar *Build Custom Godot Engine*:** las claves de Godot Secure son nuevas, y un juego exportado con los
  templates viejos no arrancaría. Cada template lleva la huella del motor del que salió; si no es la del editor, el
  export se niega. Hay que compilarlos todos otra vez.
- **Al subir de versión de Godot**, o si cambia la forma de compilarlos (`REVISION` en `config.py`): el código cambia
  solo.

Los releases viejos no se borran solos. Cuando ningún juego use una configuración, puedes borrar su release de
`godot_custom`; su `game.toml` te dice cuál era.
