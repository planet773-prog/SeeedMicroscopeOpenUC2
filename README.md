# openUC2 XIAO-Mikroskop (Seeed Studio) – deutsche Version

Eigene, deutsche Fassung von Firmware und Android-App für das **openUC2 10x AI Microscope** (Seeed Studio XIAO ESP32S3 Sense).

| Ordner | Inhalt |
|---|---|
| [`firmware/`](firmware/) | Mikroskop-Firmware mit deutscher Weboberfläche (Basis: Matchboxscope, Branch `openUC2xSEEED`, Stand 13.11.2024) |
| [`app-android/`](app-android/) | Android-App **SeeedMicroscopeConnect**, deutsch, mit stabiler WLAN-Verbindung (Basis: Espressoscope/Anglerfish-App) |

Details stehen jeweils in `LIESMICH.md` im Ordner.

## Fertige Dateien herunterladen

**Einfachster Weg:** rechts auf der Repo-Seite unter **Releases** die neueste Version öffnen und `SeeedMicroscopeConnect-….apk` bzw. `openUC2-XIAO-deutsch-….bin` herunterladen.

Zwischenstände baut GitHub automatisch, sobald sich etwas im jeweiligen Ordner ändert:

1. Oben auf den Reiter **Actions** klicken.
2. Links den Workflow wählen: **App (APK) bauen** oder **Firmware bauen**.
3. Den obersten Lauf mit dem grünen Haken öffnen.
4. Unten unter **Artifacts** herunterladen:
   - **SeeedMicroscopeConnect-APK** → enthält `SeeedMicroscopeConnect.apk`. Die Datei aufs Handy kopieren und installieren.
   - **Mikroskop-Firmware** → enthält `openUC2-XIAO-deutsch-komplett.bin`.

Einen neuen Build startest du von Hand über **Actions → Workflow → Run workflow**.

## Firmware aufspielen (Chrome oder Edge)

1. Öffne <https://espressif.github.io/esptool-js/>, verbinde das Mikroskop per USB und klicke auf **Connect**.
2. Trag die Firmware-Datei (`openUC2-XIAO-deutsch-….bin`) an der Adresse **0x0** ein und klicke auf **Program**.
3. Danach USB kurz abziehen und wieder einstecken.

Wird das Gerät nicht erkannt: BOOT-Taste gedrückt halten, während du das USB-Kabel einsteckst. Zurück zur Original-Firmware kommst du jederzeit über <https://matchboxscope.github.io/firmware/FLASH.html>.

## Lizenz

Beide Teile beruhen auf Open-Source-Projekten von Matchboxscope/openUC2. Die Original-Lizenzen liegen in den Unterordnern.

## Neue Version veröffentlichen

Ein Release entsteht, sobald ein Versions-Tag gepusht wird, z. B. `v1.1.0`. Ganz ohne Git geht das auf GitHub so: **Releases → Draft a new release → Choose a tag** (neuen Tag eingeben, z. B. `v1.1.0`) → **Publish release**. Die Dateien hängt GitHub dann nach etwa 5 Minuten automatisch an.
