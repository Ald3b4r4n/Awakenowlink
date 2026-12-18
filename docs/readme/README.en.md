# Awakenowlink

[Português](../../README.md) · **English** · [Español](README.es.md) · [简体中文](README.zh-Hans.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · [한국어](README.ko.md)

Unofficial port of *The Legend of Zelda: Link's Awakening* (Nintendo Switch) for Android ARM64. The game is recompiled on your own device and runs natively. The APK includes the launcher and the runtime. To play, use the files extracted from your own copy of the game.

Awakenowlink is based on [LAS Recomp](https://github.com/peiikai/LASRecomp) by Peiikai, now called ReAwakening. <!-- old-name-ok --> It extends the original project, above all its [cheats](#what-changes-from-the-original-project).

[**Download the latest APK**](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)

![Link in a dungeon, with the touch controls on screen](../screenshots/gameplay.webp)

## What changes from the original project

The recompilation, the runtime and the base of the Android version come from the original project. Awakenowlink adds:

- **Cheats**
  - Infinite hearts that block damage; in the original, hearts are refilled after the hit.
  - Double jump and Moon Jump, with an on-screen button or **ZL** on a controller.
  - Instant sword charge on game version 1.0.0.
  - Item search by name or ID, with items added straight to the inventory.
  - Adjustable rupee count and one-tap ammo refill.
  - A panel split into Player, Combat, Movement and Inventory, with access to the save editor.
- **Video.** An FSR 1 EASU option, which upscales the image without the extra sharpening pass, and battery temperature and thermal status next to the FPS.
- **Interface.** A launcher with its own art and animations, an in-game menu redesigned for Android and adjustable menu opacity.
- **File setup.** Recovery of the `build_info.txt` missing from the version 1.0.0 RomFS.

## Screenshots

| In-game menu | Loading a save |
|---|---|
| ![Menu bar over the game](../screenshots/menu.webp) | ![Save loading screen](../screenshots/load-file.png) |
| **Cheats: movement** | **Cheats: inventory** |
| ![Double jump, Moon Jump and companion](../screenshots/cheats-movement.png) | ![Searching for and adding items](../screenshots/cheats-inventory.png) |

## Installing on Android

**Requirements:** Android 11 or newer, an ARM64 device with a Vulkan 1.3 driver, and free space to copy the files and build the game. The launcher accepts game versions **1.0.0**, **1.0.1** and **1.1.0**.

### 1. Download and install the APK

Open the [latest release on GitHub](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest). Under **Assets**, download `Awakenowlink-<version>-arm64.apk` and open it on your phone. If Android asks, allow installs from the app that opened the APK, such as the browser or file manager, and confirm.

### 2. Copy the game files

On your phone, create a folder called **Awakenowlink**, for example inside **Documents**. Copy the extracted `exefs` and `romfs` folders into it, with all their contents and from the same game version. The launcher uses the two folders already extracted.

```text
Documents/
└── Awakenowlink/
    ├── exefs/
    └── romfs/
```

### 3. Select the folder and set up the game

1. Open Awakenowlink. If the **System** screen isn't open yet, tap **Set up game files** on the home screen.
2. Tap **Game files folder**.
3. Open the **Awakenowlink** folder, where `exefs` and `romfs` appear together, and tap **Use this folder**. Confirm access if Android asks.
4. Back in the launcher, tap **Set up game files**. Wait while the app copies and checks the files and builds the game on the device. The first setup can take a few minutes.
5. When it finishes, return to the home screen and tap **Play**. You can use the touch controls or a controller connected to your phone.

### If setup fails

- **The picker won't allow the folder.** Open the **Awakenowlink** subfolder until you see the two folders side by side. If Android blocks the location, move the **Awakenowlink** folder to **Documents** and select it again.
- **Incomplete files.** Check that the contents of `exefs` and `romfs` came from the same game version and that the copy to your phone finished. Fix the source folder on the phone and run **Set up game files** again.
- **It shows 3835 of 3836 files on version 1.0.0.** Update to Awakenowlink 0.2.2 or newer. It tries to recover the missing file if the imported copy still has a valid `exefs/build_info.txt`. If the error persists, copy `build_info.txt` from the RomFS of your original extraction to the `romfs` folder on the phone and repeat the setup.

## Updates

The launcher looks for new stable versions when it opens. To check manually, open **Check for updates** in the launcher. When there is an update, confirm the installation in Android. You can also download the latest public APK from GitHub and install it over the previous version to keep your saves and settings.

## Video and cheats

- **Video.** Open **Settings → Video** to adjust dynamic resolution, the FPS target, the bilinear filter, FSR 1 EASU, full FSR 1 and SMAA anti-aliasing.
- **Cheats.** Load a save and open **Cheats** in the in-game menu. The panel offers infinite hearts, rupee adjustment, item search and adding, unlimited ammo and, on game version 1.0.0, instant sword charge. For the double jump, jump with Roc's Feather and tap **Jump** on screen or press **ZL** on the controller. For Moon Jump, hold **Jump** or **ZL** to rise, even without the feather.

## Controls and menus

- In **Settings → Touch → Display**, use **Opacity** to set the touch controls from 15% to 100% and **Menu opacity** to set the in-game menus from 50% to 100%. Lower values leave the game more visible.
- Use the pencil at the top of the screen to move and resize the buttons. The directional control keeps the analog or digital mode chosen in the settings.
- With a game loaded, open **Cheats → Save Editor** to edit the active save. Teleporting is still under **Warp**.
- Android version 0.2.6 starts the original campaign. Old Randomizer saves are kept separately and can't be opened in this version.

## Building and publishing

On Windows, the script builds a signed APK with the public art in `dist/`. After the build it cleans up the intermediate files and keeps only the newly built APK in the folder. For a personalized build, explicitly point `AWAKENOWLINK_ART_DIR` to your local art folder. That APK gets the suffix `-personal-arm64.apk`. See the [Android build guide](../android.md) and the [project's original art](../../android/artwork).

Pushing a tag in the format `vMAJOR.MINOR.PATCH` triggers the build, verification and publication of the signed APK. The credentials are kept in the repository's secrets. Updates must keep the same signing certificate.

## Credits and license

Awakenowlink is developed by [Antonio Rafael (Ald3b4r4n)](https://github.com/Ald3b4r4n).

Based on [LAS Recomp](https://github.com/peiikai/LASRecomp) by Peiikai, distributed under the MIT license. <!-- old-name-ok -->

See the [full credits](../../CREDITS.md), the [license](../../LICENSE) and the [third-party notices](../../THIRD-PARTY-NOTICES.txt).
