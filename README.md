# LED-Matrix mit Snake

In diesem Projekt nutzen wir eine LED-Matrix aus einem langen LED-Band. Das Band verläuft zeilenweise hin und her, sodass eine Fläche entsteht. Über Koordinaten können wir die LEDs einzeln ansteuern und darauf Spiele und Animationen darstellen.

Als erstes Spiel haben wir Snake umgesetzt. Das Projekt soll nach und nach erweitert werden.

## Inhaltsverzeichnis

- [Aktueller Stand](#aktueller-stand)
- [Aufbau und Anschlüsse](#aufbau-und-anschlüsse)
- [Matrix ansteuern](#matrix-ansteuern)
- [Snake starten](#snake-starten)
- [Inhalt des Repositories](#inhalt-des-repositories)
- [Geplante Erweiterungen](#geplante-erweiterungen)

## Aktueller Stand

- Die Matrix besteht im Sketch aus **17 × 16 LEDs**, also insgesamt **272 LEDs**.
- Die LEDs werden über die Bibliothek **Adafruit NeoPixel** angesteuert.
- Eine Mapping-Funktion übersetzt die Koordinaten einer LED in ihre Position auf dem LED-Band.
- Snake lässt sich mit vier Tastern steuern. Die Schlange wächst, wenn sie Futter einsammelt. Bei einer Kollision mit dem Rand oder sich selbst endet das Spiel und startet nach einer kurzen Anzeige neu.

## Aufbau und Anschlüsse

### Schaltplan (Stand 11.12.26)

Der Schaltplan zeigt den **Arbeitsstand vom 11.12.26** und zeigt den aktuellen Aufbau. Weitere Anbauten sollen folgen und werden mit neuen Schaltplänen verdeutlicht.

![Schaltplan Stand 11.12.26](img/schaltplan_11-12.png)

Die folgenden Angaben beziehen sich auf den [Snake-Sketch](sketches/snake/snake.ino):

| Anschluss | Pin |
|---|---:|
| Datenleitung des LED-Bands | 6 |
| Taster links | 8 |
| Taster oben | 9 |
| Taster rechts | 10 |
| Taster unten | 11 |

Die Taster werden jeweils zwischen dem angegebenen Pin und GND angeschlossen. Der Sketch verwendet die internen Pull-up-Widerstände; beim Drücken wird der Eingang auf LOW gezogen.

**Stromversorgung:** 272 LEDs können bei hoher Helligkeit viel Strom benötigen. Die Stromversorgung muss für das verwendete LED-Band und die gewünschte Helligkeit ausgelegt sein. Dabei müssen LED-Band und Controller eine gemeinsame Masse (GND) haben. Die Helligkeit ist im Snake-Sketch über `BRIGHTNESS` einstellbar.

## Matrix ansteuern

Das LED-Band verläuft abwechselnd in entgegengesetzte Richtungen. Die Funktion `XY(x, y)` berücksichtigt diesen Verlauf und berechnet aus einer Koordinate den passenden LED-Index. Der Ursprung `(0, 0)` liegt in der aktuellen Konfiguration oben links.

Mit `setPixelXY(x, y, color)` lässt sich eine einzelne LED setzen. Mit `strip.show()` werden die Änderungen anschließend auf dem Band angezeigt:

```cpp
setPixelXY(0, 0, strip.Color(255, 255, 255));
strip.show();
```

Dieses Beispiel schaltet die LED oben links auf Weiß. Breite, Höhe, Laufrichtung und Ursprung lassen sich über die `MATRIX_`-Einstellungen im jeweiligen Sketch anpassen.

## Snake starten

1. Die Arduino IDE und über die Bibliotheksverwaltung die Bibliothek **Adafruit NeoPixel** installieren.
2. Die Matrix und die vier Taster passend zu den Anschlüssen oben verbinden.
3. [snake.ino](sketches/snake/snake.ino) in der Arduino IDE öffnen.
4. Das verwendete Board und den zugehörigen Port auswählen und den Sketch hochladen.
5. Die Schlange mit den vier Tastern steuern und Futter einsammeln.

## Inhalt des Repositories

```text
matrix_neopixel/
├── README.md
├── img/                      Schaltpläne und Bilder
├── sketches/                 Aktuelle Sketches, je Ordner ein Sketch
│   ├── snake/                Snake-Spiel (Hauptprojekt)
│   ├── mapping/              Einzelne LEDs über Koordinaten ansteuern
│   └── clear_all/            LEDs ausschalten
└── archiv/                   Frühere Entwicklungsstände, Datum als JJJJ_MM_TT
```

- [`sketches/snake/`](sketches/snake/) – Snake-Spiel.
- [`sketches/mapping/`](sketches/mapping/) – einfaches Beispiel für das Ansteuern einzelner LEDs über Koordinaten.
- [`sketches/clear_all/`](sketches/clear_all/) – Sketch zum Ausschalten der LEDs.
- [`archiv/`](archiv/) – Frühere Entwicklungsstände und Versuche, sortiert nach Datum.

## Geplante Erweiterungen

- Ein 3D-gedrucktes Gehäuse für die vier Taster und ein kleines Touch-Display.
- Ein Menü und Nachrichten auf dem Touch-Display.
- Weitere Spiele und Animationen für die Matrix.
