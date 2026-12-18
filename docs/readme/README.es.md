# Awakenowlink

[Português](../../README.md) · [English](README.en.md) · **Español** · [简体中文](README.zh-Hans.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · [한국어](README.ko.md)

Port no oficial de *The Legend of Zelda: Link's Awakening* (Nintendo Switch) para Android ARM64. El juego se recompila en tu propio dispositivo y se ejecuta de forma nativa. El APK incluye el launcher y el runtime. Para jugar, usa los archivos extraídos de tu propia copia del juego.

Awakenowlink se basa en [LAS Recomp](https://github.com/peiikai/LASRecomp), de Peiikai, ahora llamado ReAwakening. <!-- old-name-ok --> Amplía el proyecto original, sobre todo en los [trucos](#qué-cambia-respecto-al-proyecto-original).

[**Descargar el APK más reciente**](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)

![Link en una mazmorra, con los controles táctiles en pantalla](../screenshots/gameplay.webp)

## Qué cambia respecto al proyecto original

La recompilación, el runtime y la base de la versión para Android vienen del proyecto original. Awakenowlink añade:

- **Trucos**
  - Corazones infinitos que bloquean el daño; en el original, los corazones se rellenan después del golpe.
  - Doble salto y *Moon Jump*, con un botón en pantalla o **ZL** en el mando.
  - Carga instantánea de la espada en la versión 1.0.0 del juego.
  - Búsqueda de objetos por nombre o ID, que se añaden directamente al inventario.
  - Ajuste de la cantidad de rupias y recarga de munición con un toque.
  - Panel dividido en Jugador, Combate, Movimiento e Inventario, con acceso al editor de partida.
- **Vídeo.** Opción FSR 1 EASU, que amplía la imagen sin el paso adicional de nitidez, y temperatura de la batería y estado térmico junto a los FPS.
- **Interfaz.** Launcher con arte y animaciones propias, menú del juego rediseñado para Android y opacidad ajustable de los menús.
- **Preparación de archivos.** Recuperación del `build_info.txt` que falta en la RomFS de la versión 1.0.0.

## Capturas de pantalla

| Menú durante el juego | Cargar una partida |
|---|---|
| ![Barra de menú sobre el juego](../screenshots/menu.webp) | ![Pantalla de carga de partida](../screenshots/load-file.png) |
| **Trucos: movimiento** | **Trucos: inventario** |
| ![Doble salto, Moon Jump y acompañante](../screenshots/cheats-movement.png) | ![Búsqueda y adición de objetos](../screenshots/cheats-inventory.png) |

## Instalación en Android

**Requisitos:** Android 11 o superior, dispositivo ARM64 con driver Vulkan 1.3 y espacio libre para copiar los archivos y compilar el juego. El launcher acepta las versiones **1.0.0**, **1.0.1** y **1.1.0** del juego.

### 1. Descarga e instala el APK

Abre la [versión más reciente en GitHub](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest). En **Assets**, descarga `Awakenowlink-<versión>-arm64.apk` y ábrelo en el móvil. Si Android lo pide, permite la instalación desde la aplicación que abrió el APK, como el navegador o el gestor de archivos, y confirma.

### 2. Copia los archivos del juego

En el móvil, crea una carpeta llamada **Awakenowlink**, por ejemplo dentro de **Documentos**. Copia en ella las carpetas extraídas `exefs` y `romfs`, con todo su contenido y de la misma versión del juego. El launcher usa las dos carpetas ya extraídas.

```text
Documentos/
└── Awakenowlink/
    ├── exefs/
    └── romfs/
```

### 3. Selecciona la carpeta y prepara el juego

1. Abre Awakenowlink. Si la pantalla **Sistema** (*System*) aún no está abierta, toca **Preparar archivos** (*Set up game files*) en la pantalla de inicio.
2. Toca **Carpeta de archivos** (*Game files folder*).
3. Abre la carpeta **Awakenowlink**, donde aparecen juntas `exefs` y `romfs`, y toca **Usar esta carpeta** (*Use this folder*). Confirma el acceso si Android lo pide.
4. De vuelta en el launcher, toca **Preparar archivos** (*Set up game files*). Espera a que la aplicación copie y compruebe los archivos y compile el juego en el dispositivo. La primera preparación puede tardar unos minutos.
5. Cuando termine, vuelve a la pantalla de inicio y toca **Jugar** (*Play*). Puedes usar los controles táctiles o un mando conectado al móvil.

### Si la preparación falla

- **El selector no permite elegir la carpeta.** Abre la subcarpeta **Awakenowlink** hasta ver las dos carpetas juntas. Si Android bloquea la ubicación, mueve la carpeta **Awakenowlink** a **Documentos** y selecciónala de nuevo.
- **Archivos incompletos.** Comprueba que el contenido de `exefs` y `romfs` sea de la misma versión del juego y que la copia al móvil haya terminado. Corrige la carpeta de origen en el móvil y ejecuta de nuevo **Preparar archivos**.
- **Aparecen 3835 de 3836 archivos en la versión 1.0.0.** Actualiza a Awakenowlink 0.2.2 o superior. Intenta recuperar el archivo que falta si la copia importada aún tiene un `exefs/build_info.txt` válido. Si el error continúa, copia el `build_info.txt` de la RomFS de tu extracción original a la carpeta `romfs` del móvil y repite la preparación.

## Actualizaciones

El launcher busca nuevas versiones estables al abrirse. Para comprobarlo manualmente, abre **Check for updates** en el launcher. Cuando haya una actualización, confirma la instalación en Android. También puedes descargar el APK público más reciente desde GitHub e instalarlo sobre la versión anterior para conservar las partidas y los ajustes.

## Vídeo y trucos

- **Vídeo.** Abre **Ajustes → Vídeo** para configurar la resolución dinámica, el objetivo de FPS, el filtro bilineal, FSR 1 EASU, FSR 1 completo y el antialiasing SMAA.
- **Trucos.** Carga una partida y abre **Trucos** (*Cheats*) en el menú del juego. El panel ofrece corazones infinitos, ajuste de rupias, búsqueda y adición de objetos, munición ilimitada y carga instantánea de la espada en la versión 1.0.0 del juego. Para el doble salto, salta con la Pluma de Roc y toca **Jump** en pantalla o pulsa **ZL** en el mando. Para el *Moon Jump*, mantén pulsado **Jump** o **ZL** para subir, incluso sin la pluma.

## Controles y menús

- En **Ajustes → Táctil → Pantalla**, usa **Opacity** para ajustar los controles táctiles del 15% al 100% y **Menu opacity** para ajustar los menús durante la partida del 50% al 100%. Los valores más bajos dejan ver mejor el juego.
- Usa el lápiz de la parte superior de la pantalla para mover y redimensionar los botones. El control direccional conserva el modo analógico o digital elegido en los ajustes.
- Con una partida cargada, abre **Trucos → Editor de partida** para editar la partida activa. El teletransporte sigue en **Teletransporte**.
- La versión 0.2.6 para Android inicia la campaña original. Las partidas antiguas del Randomizer se guardan por separado y no se pueden abrir en esta versión.

## Compilación y publicación

En Windows, el script genera en `dist/` un APK firmado con el arte público. Al terminar la compilación, limpia los archivos intermedios y conserva en la carpeta solo el APK recién generado. Para una compilación personalizada, indica explícitamente en `AWAKENOWLINK_ART_DIR` la carpeta de arte local. Ese APK recibe el sufijo `-personal-arm64.apk`. Consulta la [guía de compilación para Android](../android.md) y el [arte original del proyecto](../../android/artwork).

Al enviar una etiqueta con el formato `vMAJOR.MINOR.PATCH` se inician la compilación, la verificación y la publicación del APK firmado. Las credenciales se guardan en los secretos del repositorio. Las actualizaciones deben mantener el mismo certificado de firma.

## Créditos y licencia

Desarrollo de Awakenowlink por [Antonio Rafael (Ald3b4r4n)](https://github.com/Ald3b4r4n).

Basado en [LAS Recomp](https://github.com/peiikai/LASRecomp), de Peiikai, distribuido bajo la licencia MIT. <!-- old-name-ok -->

Consulta los [créditos completos](../../CREDITS.md), la [licencia](../../LICENSE) y los [avisos de terceros](../../THIRD-PARTY-NOTICES.txt).
