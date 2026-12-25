# Hinweise für Coding-Agenten

Interaktive 3D-Szenen in reinem WebGL 2, ohne Laufzeit-Bibliotheken. Eine App, mehrere Szenen (`schacht`, `kueste`, `outpost`), veröffentlicht als statische Seite auf GitHub Pages. Hintergründe stehen in `docs/architektur.md`. Lies die Datei, bevor du Shader, Lichtvolumen, Geometrie oder den Szenenwechsel änderst.

## Befehle

```sh
node build.mjs                # baut dist/ samt Syntaxprüfung, braucht keine Pakete
node build.mjs --serve        # zusätzlich http://localhost:8080, baut bei Änderungen neu
npm install && npx playwright install chromium   # einmalig für den Test
npm test                      # alle Szenen, Handy, Menü, Fahrzeug, Personen, Szenenwechsel, Einzeldatei; Bilder in tests/out/
npm test -- kueste 2026-12-24T16:30Z 0 Diensttür # ein Bild: Szene, Zeit, Wettercode, Ansicht
npm run format                # Prettier für JS, CSS, HTML
tools/scene.sh kueste         # Geometrie aus C++ neu erzeugen (g++)
tools/scene.sh kueste --light # zusätzlich das Licht neu backen (dauert 10 bis 30 Minuten)
```

`CHROME=/pfad/zu/chrome npm test` nutzt einen vorhandenen Browser. Ohne Grafikkarte dauert ein Bild etwa eine Sekunde, das ist normal.

## Wo was liegt

| Pfad | Inhalt |
| --- | --- |
| `build.mjs` | Liste und Reihenfolge aller Quelldateien |
| `src/scenes/<id>.js`, `.glsl` | Beschreibung einer Szene und ihre Shader-Funktionen |
| `src/app/` | lebt so lange wie die Seite: Uhr, Wetter, Flüge, Gezeiten, Menü |
| `src/engine/` | Rumpf von `main()`, läuft je Szene einmal neu |
| `src/shaders/`, `src/shaders.js` | GLSL und seine Zusammensetzung |
| `scenes/<id>/` | erzeugte Daten, nie von Hand ändern |
| `tools/geometry/` | C++-Quellen der Geometrie (`<id>.cpp`), `export.cpp`, `bake.cpp` |

## Regeln, die man dem Code nicht ansieht

- **Keine ES-Module.** Die Dateien in `src/` werden aneinandergehängt und teilen sich einen Gültigkeitsbereich. `import` und `export` gehen nicht, Namen müssen über alle Dateien eindeutig sein, und eine neue Datei muss in `build.mjs` eingetragen werden.
- **Dateien in `src/engine/` sind Teile einer Funktion.** `return` und `await` auf oberster Ebene sind dort Absicht.
- **Shader sind Template-Literale.** `${SCENE…}` wird je Szene eingesetzt, Backticks sind verboten. GLSL-Zahlen brauchen einen Punkt, deshalb `toFixed()`.
- **Shader müssen auf Handys laufen.** Jeder Fragment-Shader beginnt mit `common.glsl` oder `post-common.glsl`, denn dort steht `precision highp sampler2D`. Ohne diese Zeile lesen Handy-GPUs die Tiefe zu ungenau, und der Himmel wird schwarz. `pow()` nie mit negativer Basis aufrufen, das ergibt dort NaN. Beides fällt auf dem PC nicht auf.
- **Es gibt zwei Fassungen.** `LITE` ist auf Handys und Tablets oder mit Qualität „Mobil“ wahr, im JavaScript wie im GLSL. Vereinfachungen für schwache Geräte immer dahinter setzen, das PC-Bild bleibt unverändert.
- **Die Engine kennt keine einzelne Szene.** Kein `if (SCENE.id === …)`. Besonderheiten werden als Feld in `SCENES.<id>` beschrieben. Fehlt ein optionales Feld (`falls`, `rail`, `streams`, `tide`, `ground` …), muss die Engine damit umgehen können.
- **Regler werden zentral gespeichert.** Ein neuer Regler in der Steuerung gehört in `CONTROLS` in `app/settings.js`. Er kommt in einen der Bereiche (`data-tab`) und erscheint mit `data-if="id:wert"` nur, solange er etwas bewirkt. Sein Startwert im HTML ist der Standard, auf den das Zurücksetzen führt. Alles andere, was sich der Browser merken soll, läuft über `LS`.
- **Die Uhr ist echt, der Himmel ist einstellbar.** `stamp()` ist die wirkliche Zeit für Uhr, Gezeiten und Wetter. `moment()` ist die Tages- und Jahreszeit der Szene und nur für Sonne, Mond und Sterne da.
- **Symbole brauchen Text.** Knöpfe mit Symbol über `setIcon` und `setTip` anlegen, dann stimmen Vorlesetext, Tooltip und die Beschriftung auf Touch-Geräten.
- **Szenenwechsel räumt auf.** Listener und Intervalle in `src/engine/` laufen über die dort überdeckten `addEventListener` und `setInterval`, damit `quit()` sie entfernt. Nicht über `window.` umgehen.
- **Lampen hängen an Nummern.** `scene.json` und `light.png` gehören zusammen. Nach dem Hinzufügen, Entfernen oder Verschieben von Lampen mit `--light` neu backen.
- **Das Lichtraster steht doppelt.** Werte in `SCENES.<id>.volume` und am Ende von `tools/geometry/<id>.cpp` müssen übereinstimmen.
- **Die Raupe steht an einer Stelle im Code.** `CRAWLER_AT` und `CRAWLER_TO` in `kueste_towers.hpp` setzen Fahrzeug und ebenen Boden. Die Kettenspuren stehen getrennt davon unter `tracks.belts` in `src/scenes/kueste.js`.
- **Das fahrende Fahrzeug ist ein eigenes Teil.** `scenes/kueste/scene.json` enthält es als `car`, Kettenglieder und Räder tragen Nummern (`MT.tag`) und werden im Shader bewegt. `SCENE.rover` in `src/scenes/kueste.js` legt Maße, Ziele und Pausen fest, `engine/rover.js` sucht die Wege. Ohne das Feld gibt es in der Szene kein Fahrzeug.
- **Spuren sind gespeicherte Fahrten.** `LS` hält unter `kaskade-spuren` die Wege, nicht das Bild. Beim Laden werden sie neu in die Spurkarte gedrückt. Wer das Format in `rover.js` ändert, muss alte Einträge verwerfen oder umrechnen.
- **Personen brauchen kein neues Licht.** Figuren, Türen und Leitern sind Teile in `m`, sie ändern weder `p` noch Lampen. Sobald ein Grundkörper dazukommt, gilt wieder `--light`.
- **Das Gelände des Outposts entsteht im Browser.** Felswände, Berge, Bäume und Stadtlichter rechnet `engine/land.js` beim Start aus `SCENE.land`, gespeichert ist davon nichts. Der Zufall dort ist fest, ein Aufruf mehr verschiebt alles danach.
- **Das Pult folgt der Vorlage.** In `outpost_room.hpp` setzen `P1.at(u, v)` und `desk(u, v)` Dinge über ihre Bildpunkte im Referenzbild (1796 × 1010). Die erste Ansicht in `src/scenes/outpost.js` gehört dazu und darf sich nicht einzeln ändern. Die beiden Fensterebenen stehen dreimal: C++, `inside`/`bounds` und `indoor` in `outpost.glsl`.
- **Nichts steckt ineinander.** Gegenstände auf dem Pult setzt `slab4()` über vier Bildpunkte, `reg()` meldet ihren Platz an. `clash()` nennt beim Lauf von `tools/scene.sh outpost` jede Überschneidung, die Ausgabe muss leer bleiben.
- **`wip`** in der Beschreibung einer Szene setzt ein Abzeichen in die Auswahl. Ist die Szene fertig, kommt die Zeile raus.
- **Bildschirme brauchen eine Quelle.** Echte Werte zeigen, wo die Seite welche hat. Neue Bilder bekommen eine Nummer in `SIZE` und eine Zeichenfunktion in `ink` (`engine/displays.js`).
- **Es soll ruhig bleiben.** Neue Abläufe über `limit()` und lange Pausen laufen lassen, nicht mehr Personen gleichzeitig zeigen.
- **Zufallsfolgen in C++ sind fest.** Ein zusätzlicher Aufruf von `r()` mitten in einer Funktion verschiebt alles, was danach kommt. Neues gehört ans Ende oder bekommt einen eigenen `R r{…}`.

## Gestaltung

- Lampen und Fenster leuchten ruhig, nichts flackert. Alles sieht heil und in Betrieb aus.
- Klänge sind leise, tief und gleichmäßig, passend zum Arbeiten im Hintergrund.
- Bedienelemente erscheinen nur, solange die Maus bewegt wird oder ein Bereich geöffnet ist.
- Raumschiffe verhalten sich wie echte Linienflüge: weit weg, in wahrer Richtung und wahrem Tempo. Flugdaten zeigen sich nur beim Hinsehen.
- Nasse Flächen sehen nass aus, die Sonne kommt aus der echten Richtung.
- Bauteile brauchen einen Zweck: Treppen führen irgendwohin, Rohre beginnen und enden, Spuren haben ein Ziel.
- Texte auf der Seite sind deutsch, Kommentare im Code englisch.
- Leistung zählt. Eine Änderung am Bild sollte im Überblick beider Szenen keine spürbare Rechenzeit kosten.

## Vor dem Abschluss

1. `node build.mjs` läuft durch.
2. `npm test` meldet `no errors`.
3. Bei sichtbaren Änderungen die Bilder in `tests/out/` ansehen, bei Tag und bei Nacht, in allen Szenen, am PC und als `*-handy`.
4. `dist/` und `tests/out/` werden nicht eingecheckt.

Neue externe Dienste, Schriften oder Bibliotheken nur nach Rücksprache. Sie gehören dann auch in den Abschnitt „Dienste und Datenschutz“ der `README.md`.
