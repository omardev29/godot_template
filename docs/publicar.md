# Publicar

## Google Play

Hace falta, en este orden:

1. **Cuenta de Play Console** — 25 USD, pago único.
2. **`[android] package`** con tu identificador real, p. ej.
   `com.omardev29.mijuego`, y `"android-aab"` en `plataformas`. **Play rechaza cualquier `com.example.*`**, que es el
   placeholder que trae Godot. Sin él la validación falla.
3. **La primera subida tiene que ser manual.** Play exige que la ficha de la app exista
   antes de aceptar nada por API. No hay forma de saltarse esto.
4. **Service account** con rol *Release manager* → su JSON en el secret
   `PLAY_SERVICE_ACCOUNT_JSON`.
5. **`[deploy] play`**: `internal`, `alpha`, `beta` o `production`.

> ⚠️ El job de Play está **escrito pero sin terminar**: falta la llamada a la Play Developer
> API. Está así a propósito — no se puede probar sin cuenta, y dejarlo "casi hecho" fingiendo
> que funciona sería peor. Si lo configuras, falla con un mensaje que lo dice.

## Firma de Android (APK y AAB)

Sin secrets, el pipeline genera un keystore **efímero** en cada run: el APK se instala para
pruebas, pero **cada ejecución firma con una clave distinta**, así que no sirve para
actualizar una app ya publicada.

Para firmar de verdad:

| Clave | Tipo |
|---|---|
| `ANDROID_KEYSTORE_BASE64` | Secret — tu `.keystore` en base64 |
| `ANDROID_KEYSTORE_USER` | Secret — el alias |
| `ANDROID_KEYSTORE_PASSWORD` | Secret |

```bash
base64 -w0 mi-clave.keystore    # esto es lo que va en ANDROID_KEYSTORE_BASE64
```

**Guarda ese keystore fuera de aquí y no lo pierdas**: Play ata la app a su firma para
siempre. Perderlo significa no poder actualizar nunca más.

## iOS — de lo que produce el CI a la App Store

El pipeline genera un **proyecto Xcode sin firmar**, no un `.ipa`. No es una limitación que
se pueda quitar: firmar exige una cuenta de Apple Developer (99 USD/año) y un Mac con Xcode.
Apple no permite firmar desde ningún otro sitio.

Godot lo hace con `export_project_only=true`, y el CI inyecta un team ID
**`CIPLACEHOLDER`** para que el export pueda completarse sin credenciales.

### Qué recibes en el artifact `game-ios-xcode`

```
game-ios/
├── game-ios.xcodeproj/          ← esto es lo que se abre en Xcode
├── game-ios/
│   ├── game-ios.pck             ← el juego
│   ├── dummy.cpp, main.m, ...
│   └── Images.xcassets/
└── ...
```

### Pasos, cuando tengas la cuenta y el Mac

**1. Consigue tu Team ID.** En [developer.apple.com/account](https://developer.apple.com/account)
→ *Membership details*. Son 10 caracteres alfanuméricos, tipo `A1B2C3D4E5`.

**2. Sustituye el placeholder.** Dos formas:

*En Xcode (más simple):* abre `game-ios.xcodeproj`, ve a **Signing & Capabilities**, marca
*Automatically manage signing* y elige tu equipo en el desplegable. Xcode reescribe el team
ID solo.

*O antes de exportar, para no repetirlo cada vez:* pon tu team ID en el preset y el CI dejará
de inyectar el placeholder — el workflow solo lo pone **si el campo está vacío**:

```ini
# export_presets.cfg, en el preset de iOS
application/app_store_team_id="A1B2C3D4E5"
```

**3. Registra el Bundle ID.** Tiene que coincidir **exactamente** con el del preset
(`application/bundle_identifier`, hoy `com.omardev29.godottemplate`). Se crea en
*Certificates, Identifiers & Profiles → Identifiers*.

**4. Compila y archiva.** En Xcode: *Product → Archive*. Necesitas un dispositivo real o
"Any iOS Device" como destino — con el simulador seleccionado la opción *Archive* está
deshabilitada.

**5. Sube.** Desde el Organizer que se abre tras el archivado: *Distribute App → App Store
Connect*. O con `xcrun altool` desde la terminal si lo prefieres automatizado.

### Detalles que suelen morder

| Síntoma | Causa |
|---|---|
| *"Signing for X requires a development team"* | Sigue el `CIPLACEHOLDER`. Paso 2 |
| *"No profiles for 'com.x.y' were found"* | El Bundle ID no está registrado. Paso 3 |
| *Archive* en gris | Tienes un simulador seleccionado. Cambia a "Any iOS Device" |
| El juego arranca en negro | Falta el `.pck`. Comprueba que está en *Build Phases → Copy Bundle Resources* |

### Por qué no se puede automatizar en este pipeline

Aunque tuvieras la cuenta, firmar en CI exigiría meter el certificado `.p12` y el
*provisioning profile* como secretos, importarlos a un llavero temporal del runner y
gestionar su caducidad. Es posible —`fastlane match` existe para eso— pero es un proyecto en
sí mismo y **los certificados caducan cada año**, así que se rompería solo.

Mientras el objetivo sea publicar de vez en cuando, archivar a mano desde Xcode es más fiable.

### Y lo mismo aplica a Firebase Test Lab

`gcloud firebase test ios run` exige un `.ipa` **firmado**. Sin cuenta de Apple no hay `.ipa`,
así que el job de test en dispositivo real solo cubre Android. No es un olvido.

## Firebase Test Lab (opcional)

Ejecuta el juego en **Android reales** en la nube: `[tests] firebase_proyecto` con el ID del proyecto y
el secreto `GCP_SA_KEY`. iOS no se puede: exige un `.ipa` firmado.
