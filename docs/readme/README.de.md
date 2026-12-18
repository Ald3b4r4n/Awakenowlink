# Awakenowlink

[Português](../../README.md) · [English](README.en.md) · [Español](README.es.md) · [简体中文](README.zh-Hans.md) · [日本語](README.ja.md) · **Deutsch** · [한국어](README.ko.md)

Inoffizieller Port von *The Legend of Zelda: Link's Awakening* (Nintendo Switch) für Android ARM64. Das Spiel wird auf deinem eigenen Gerät rekompiliert und läuft nativ. Die APK enthält den Launcher und die Laufzeitumgebung. Zum Spielen brauchst du die extrahierten Dateien deiner eigenen Kopie des Spiels.

Awakenowlink basiert auf [LAS Recomp](https://github.com/peiikai/LASRecomp) von Peiikai, das heute ReAwakening heißt. <!-- old-name-ok --> Es erweitert das ursprüngliche Projekt, vor allem bei den [Cheats](#was-sich-gegenüber-dem-ursprünglichen-projekt-ändert).

[**Neueste APK herunterladen**](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)

![Link in einem Dungeon, mit den Touch-Bedienelementen auf dem Bildschirm](../screenshots/gameplay.webp)

## Was sich gegenüber dem ursprünglichen Projekt ändert

Die Rekompilierung, die Laufzeitumgebung und die Grundlage der Android-Version stammen aus dem ursprünglichen Projekt. Awakenowlink ergänzt:

- **Cheats**
  - Unendlich Herzen, die Schaden blockieren; im Original werden die Herzen nach dem Treffer aufgefüllt.
  - Doppelsprung und *Moon Jump*, per Schaltfläche auf dem Bildschirm oder **ZL** am Controller.
  - Sofortiges Aufladen des Schwerts in Spielversion 1.0.0.
  - Gegenstandssuche nach Name oder ID, mit direktem Hinzufügen zum Inventar.
  - Einstellbare Anzahl an Rubinen und Auffüllen der Munition mit einem Tippen.
  - Ein Bereich mit den Kategorien Spieler, Kampf, Bewegung und Inventar sowie Zugriff auf den Spielstand-Editor.
- **Video.** Option FSR 1 EASU, die das Bild ohne den zusätzlichen Schärfungsschritt hochskaliert, sowie Akkutemperatur und thermischer Status neben den FPS.
- **Oberfläche.** Launcher mit eigener Grafik und eigenen Animationen, für Android neu gestaltetes Spielmenü und einstellbare Deckkraft der Menüs.
- **Einrichtung der Dateien.** Wiederherstellung der in der RomFS von Version 1.0.0 fehlenden `build_info.txt`.

## Screenshots

| Menü im Spiel | Spielstand laden |
|---|---|
| ![Menüleiste über dem Spiel](../screenshots/menu.webp) | ![Bildschirm zum Laden des Spielstands](../screenshots/load-file.png) |
| **Cheats: Bewegung** | **Cheats: Inventar** |
| ![Doppelsprung, Moon Jump und Begleiter](../screenshots/cheats-movement.png) | ![Gegenstände suchen und hinzufügen](../screenshots/cheats-inventory.png) |

## Installation unter Android

**Voraussetzungen:** Android 11 oder neuer, ein ARM64-Gerät mit Vulkan-1.3-Treiber und freier Speicherplatz, um die Dateien zu kopieren und das Spiel zu kompilieren. Der Launcher akzeptiert die Spielversionen **1.0.0**, **1.0.1** und **1.1.0**.

### 1. APK herunterladen und installieren

Öffne die [neueste Version auf GitHub](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest). Lade unter **Assets** die Datei `Awakenowlink-<Version>-arm64.apk` herunter und öffne sie auf dem Smartphone. Wenn Android danach fragt, erlaube die Installation aus der App, mit der du die APK geöffnet hast, etwa dem Browser oder Dateimanager, und bestätige.

### 2. Spieldateien kopieren

Erstelle auf dem Smartphone einen Ordner namens **Awakenowlink**, zum Beispiel in **Dokumente**. Kopiere die extrahierten Ordner `exefs` und `romfs` mit ihrem gesamten Inhalt und aus derselben Spielversion hinein. Der Launcher verwendet die beiden bereits extrahierten Ordner.

```text
Dokumente/
└── Awakenowlink/
    ├── exefs/
    └── romfs/
```

### 3. Ordner auswählen und Spiel einrichten

1. Öffne Awakenowlink. Falls der Bildschirm **System** noch nicht geöffnet ist, tippe auf dem Startbildschirm auf **Spieldateien einrichten** (*Set up game files*).
2. Tippe auf **Spieldateien-Ordner** (*Game files folder*).
3. Öffne den Ordner **Awakenowlink**, in dem `exefs` und `romfs` zusammen angezeigt werden, und tippe auf **Diesen Ordner verwenden** (*Use this folder*). Bestätige den Zugriff, wenn Android danach fragt.
4. Tippe zurück im Launcher auf **Spieldateien einrichten** (*Set up game files*). Warte, bis die App die Dateien kopiert und geprüft und das Spiel auf dem Gerät kompiliert hat. Die erste Einrichtung kann einige Minuten dauern.
5. Kehre danach zum Startbildschirm zurück und tippe auf **Spielen** (*Play*). Du kannst die Touch-Steuerung oder einen mit dem Smartphone verbundenen Controller verwenden.

### Wenn die Einrichtung fehlschlägt

- **Der Ordner lässt sich nicht auswählen.** Öffne den Unterordner **Awakenowlink**, bis du die beiden Ordner nebeneinander siehst. Falls Android den Speicherort sperrt, verschiebe den Ordner **Awakenowlink** nach **Dokumente** und wähle ihn erneut aus.
- **Unvollständige Dateien.** Prüfe, ob der Inhalt von `exefs` und `romfs` aus derselben Spielversion stammt und das Kopieren auf das Smartphone abgeschlossen ist. Korrigiere den Quellordner auf dem Smartphone und führe **Spieldateien einrichten** erneut aus.
- **Bei Version 1.0.0 werden 3835 von 3836 Dateien angezeigt.** Aktualisiere auf Awakenowlink 0.2.2 oder neuer. Diese Version versucht, die fehlende Datei wiederherzustellen, wenn die importierte Kopie noch eine gültige `exefs/build_info.txt` enthält. Bleibt der Fehler bestehen, kopiere die `build_info.txt` aus der RomFS deiner ursprünglichen Extraktion in den Ordner `romfs` auf dem Smartphone und wiederhole die Einrichtung.

## Updates

Der Launcher sucht beim Öffnen nach neuen stabilen Versionen. Um manuell zu prüfen, öffne im Launcher **Check for updates**. Wenn ein Update verfügbar ist, bestätige die Installation in Android. Du kannst auch die neueste öffentliche APK von GitHub herunterladen und über die vorherige Version installieren, um Spielstände und Einstellungen zu behalten.

## Video und Cheats

- **Video.** Öffne **Einstellungen → Video**, um dynamische Auflösung, FPS-Ziel, bilinearen Filter, FSR 1 EASU, vollständiges FSR 1 und SMAA-Kantenglättung einzustellen.
- **Cheats.** Lade einen Spielstand und öffne **Cheats** im Spielmenü. Dort findest du unendlich Herzen, die Anpassung der Rubine, das Suchen und Hinzufügen von Gegenständen, unbegrenzte Munition und in Spielversion 1.0.0 das sofortige Aufladen des Schwerts. Für den Doppelsprung springst du mit der Greifenfeder (*Roc's Feather*) und tippst auf dem Bildschirm auf **Jump** oder drückst **ZL** am Controller. Für den *Moon Jump* hältst du **Jump** oder **ZL** gedrückt, um aufzusteigen, auch ohne die Feder.

## Steuerung und Menüs

- Unter **Einstellungen → Touch → Anzeige** stellst du mit **Opacity** die Touch-Steuerung von 15 % bis 100 % und mit **Menu opacity** die Menüs im Spiel von 50 % bis 100 % ein. Bei niedrigeren Werten ist mehr vom Spiel zu sehen.
- Mit dem Stift oben auf dem Bildschirm kannst du die Schaltflächen verschieben und ihre Größe ändern. Das Richtungsfeld behält den in den Einstellungen gewählten analogen oder digitalen Modus bei.
- Öffne bei geladenem Spiel **Cheats → Spielstand-Editor**, um den aktiven Spielstand zu bearbeiten. Das Teleportieren findest du weiterhin unter **Warp**.
- Android-Version 0.2.6 startet die ursprüngliche Kampagne. Alte Randomizer-Spielstände bleiben getrennt gespeichert und können in dieser Version nicht geöffnet werden.

## Kompilieren und Veröffentlichen

Unter Windows erzeugt das Skript in `dist/` eine signierte APK mit der öffentlichen Grafik. Nach dem Kompilieren löscht es die Zwischendateien und behält nur die neu erstellte APK im Ordner. Für eine personalisierte Version gibst du in `AWAKENOWLINK_ART_DIR` ausdrücklich deinen lokalen Grafikordner an. Diese APK erhält das Suffix `-personal-arm64.apk`. Siehe die [Build-Anleitung für Android](../android.md) und die [Originalgrafik des Projekts](../../android/artwork).

Das Pushen eines Tags im Format `vMAJOR.MINOR.PATCH` startet das Kompilieren, Prüfen und Veröffentlichen der signierten APK. Die Zugangsdaten liegen in den Secrets des Repositorys. Updates müssen dasselbe Signaturzertifikat verwenden.

## Mitwirkende und Lizenz

Awakenowlink wird von [Antonio Rafael (Ald3b4r4n)](https://github.com/Ald3b4r4n) entwickelt.

Basiert auf [LAS Recomp](https://github.com/peiikai/LASRecomp) von Peiikai, veröffentlicht unter der MIT-Lizenz. <!-- old-name-ok -->

Siehe die [vollständigen Credits](../../CREDITS.md), die [Lizenz](../../LICENSE) und die [Hinweise zu Drittanbietern](../../THIRD-PARTY-NOTICES.txt).
