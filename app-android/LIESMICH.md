# SeeedMicroscopeConnect – Android-App für das openUC2 XIAO-Mikroskop

Grundlage ist die Espressoscope/Anglerfish-App von Matchboxscope (Stand August 2023), angepasst für das openUC2 XIAO-Mikroskop.

## Was verbessert wurde

**Verbindung**
- Die App bindet ihren Datenverkehr fest an das WLAN. Android leitet ihn deshalb nicht mehr über die mobilen Daten um, weil das Mikroskop-WLAN kein Internet hat. Das war der Hauptgrund, warum keine Verbindung zustande kam.
- Neuer Stream-Leser: Im Original wurden Bilddaten über zwei Puffer gleichzeitig gelesen. Dabei gingen Bytes verloren und der Stream riss ab. Ausserdem schreibt die App nicht mehr jedes Bild auf den Speicher, das Bild ist also flüssiger.
- Reisst die Verbindung ab, verbindet sich die App automatisch neu. Sie wartet dabei 1 bis 8 Sekunden.
- Die App zeigt den Verbindungsstatus mit verständlichen Meldungen an, zum Beispiel „Mikroskop nicht erreichbar – mit dessen WLAN verbunden?“.
- Der Knopf „Verbinden“ wird zu „Trennen“. Läuft die App im Hintergrund, pausiert der Stream.

**Funktionen**
- „Foto“ speichert das Originalbild vom Mikroskop ohne erneute Komprimierung. Im Original schlug das Speichern auf neueren Android-Versionen wegen einer Berechtigung fehl.
- „Aufnahme“ speichert jedes empfangene Bild. Im Original lief hier eine Endlosschleife, die immer wieder dasselbe Bild schrieb.
- Die Galerie zeigt die neuesten Bilder zuerst und lädt nur kleine Vorschaubilder, damit es keine Speicherfehler gibt. Tippen öffnet ein Bild.
- Neuer Knopf „Letztes Foto teilen“, zum Beispiel per WhatsApp, Mail oder Drive.
- Fokus: Der Schieber zeigt die Schrittzahl. Beim Loslassen fährt der Fokus, und der Schieber springt zurück in die Mitte, wie in der Weboberfläche.
- Die Auflösung wird mit Namen angezeigt (z. B. „SVGA 800×600“).
- Zeitraffer Start/Stopp funktioniert jetzt richtig. Im Original wurde immer „an“ gesendet.
- Der Bildschirm bleibt an, solange die App offen ist.

**Allgemein**
- Komplett deutsche Oberfläche, auch die Statusseite mit deutschen Feldnamen.
- Build auf aktuellen Stand gebracht (Android Gradle Plugin 8.5, Ziel Android 14). Das alte Build-System liess sich nicht mehr bauen, weil jcenter abgeschaltet ist.
- Eigene App-ID `io.github.espressoscope.de`: Die Originalapp kann installiert bleiben.

## APK bauen – Variante A: GitHub

GitHub baut die APK bei jeder Änderung automatisch: Reiter **Actions** → „App (APK) bauen“ → letzter Lauf → unten unter **Artifacts** „SeeedMicroscopeConnect-APK“ herunterladen und entpacken.

## APK bauen – Variante B: Android Studio

1. Installiere [Android Studio](https://developer.android.com/studio).
2. Öffne diesen Ordner über *File → Open*. Gradle synchronisiert sich dann selbst, das dauert beim ersten Mal ein paar Minuten.
3. Menü *Build → Build App Bundle(s) / APK(s) → Build APK(s)*. Danach liegt die APK unter `app/build/outputs/apk/debug/`.

## Auf dem Handy installieren

1. Kopiere `SeeedMicroscopeConnect.apk` aufs Handy und öffne die Datei.
2. Erlaube „Installation aus unbekannten Quellen“, wenn Android danach fragt.
3. Verbinde das Handy mit dem WLAN des Mikroskops. Wenn Android fragt, ob du ohne Internet verbunden bleiben willst: **Ja**.
4. Öffne die App. Die IP ist `192.168.4.1`. Dann auf **Verbinden** tippen.
