# Awakenowlink

Awakenowlink is an Android ARM64 launcher and native runtime for the Switch release of Link's Awakening. It is developed by [Antonio Rafael (Ald3b4r4n)](https://github.com/Ald3b4r4n).

## Install

1. Install the ARM64 APK from [GitHub Releases](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest).
2. Copy your own extracted **exefs** and **romfs** folders to your phone and select their parent in the launcher.
3. Let the app compile the game on the device. The APK contains the launcher and runtime.

Android 11 or later and a Vulkan 1.3 driver are required. The launcher checks for stable updates on startup. You can also select **Check for updates** in the launcher and confirm installation in Android.

## Video and cheats

The launcher exposes dynamic resolution, the frame rate target, bilinear scaling, FSR 1 EASU, full FSR 1 and SMAA. Load a save and open **Cheats** in the in-game menu to edit hearts, rupees and inventory, enable unlimited ammo or use the movement cheats. Instant sword charge targets game version 1.0.0. Double jump uses ZL after a normal jump. Moon jump rises while ZL is held.

## Build and release

See [the Android build guide](docs/android.md). The Windows build script puts its release APK in **dist** and cleans the intermediates. Local artwork overrides are passed through **AWAKENOWLINK_ART_DIR**. A build with local artwork ends in **-personal-arm64.apk**. Public builds use the [original artwork](android/artwork).

Pushing a tag in the form **vMAJOR.MINOR.PATCH** builds, verifies and publishes a signed APK. Release signing credentials live in GitHub repository secrets. Preserve the signing certificate across releases so Android can update the existing installation.

See [credits](CREDITS.md), [license](LICENSE) and [third-party notices](THIRD-PARTY-NOTICES.txt).
