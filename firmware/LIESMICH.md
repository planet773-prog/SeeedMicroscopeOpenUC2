# openUC2 XIAO Mikroskop – Firmware mit deutscher Oberfläche

Grundlage ist die Original-Firmware des Mikroskops: Matchboxscope `matchboxscope-simplecamera`, Branch `openUC2xSEEED`, Stand 13.11.2024. Diese Firmware spielt auch der Matchboxscope-Flasher auf.

## Was geändert ist

- `main/index_ov2640.h`: Hauptseite mit allen Einstellungen, komplett auf Deutsch
- `main/index_other.h`: einfache Ansicht, Stream-Viewer, Zugangsportal und Fehlerseite auf Deutsch
- `main/index_gallery.h`: Dateiliste auf Deutsch
- `platformio.ini`: Plattform auf `espressif32@6.9.0` festgelegt (Arduino-Core 2.0.17, passend zum Stand der Original-Firmware). Im Original steht hier der aktuelle Git-Stand der Plattform, und der lässt sich heute nicht mehr sicher bauen.

Kamerafunktionen, WLAN-Hotspot, Steuerbefehle und Code sind unverändert. Die Systeminfo-Seite (`/dump`) bleibt englisch.

## Bauen

Am einfachsten: GitHub baut die Firmware bei jeder Änderung automatisch (Reiter **Actions** → „Firmware bauen“, unten unter **Artifacts**). Siehe README im Hauptordner.

### Selbst bauen (Windows, VS Code + PlatformIO)

1. Installiere [VS Code](https://code.visualstudio.com/) und darin die Erweiterung **PlatformIO IDE**.
2. Entpacke diesen Ordner und öffne ihn in VS Code über *Datei → Ordner öffnen*.
3. PlatformIO erkennt das Projekt. Klicke in der blauen Leiste unten auf das Häkchen (**Build**). Beim ersten Mal lädt PlatformIO einige Minuten lang die Werkzeuge herunter.
4. Wenn der Build durchläuft, liegen die Dateien in `.pio\build\seeed_xiao_esp32s3\`.

## Flashen

**Variante A, direkt aus VS Code:**
- Schliess das Mikroskop per USB an und klicke unten auf den Pfeil (**Upload**).
- Wenn kein Port gefunden wird: Halte BOOT gedrückt, während du das USB-Kabel einsteckst.

**Variante B, im Browser (Chrome oder Edge):**
1. Öffne <https://espressif.github.io/esptool-js/>, wähle **Connect** und dann den Port des Mikroskops.
2. Trag diese Dateien mit den folgenden Adressen ein:

   | Adresse | Datei |
   |---|---|
   | 0x0 | `.pio\build\seeed_xiao_esp32s3\bootloader.bin` |
   | 0x8000 | `.pio\build\seeed_xiao_esp32s3\partitions.bin` |
   | 0xe000 | `build\boot_app0.bin` (liegt in diesem Ordner) |
   | 0x10000 | `.pio\build\seeed_xiao_esp32s3\firmware.bin` |

3. Klicke auf **Program**. Danach USB kurz abziehen und wieder einstecken.

## Zurück zum Original

Spiel im Matchboxscope-Flasher (<https://matchboxscope.github.io/firmware/FLASH.html>) einfach wieder die Standard-Firmware auf.
