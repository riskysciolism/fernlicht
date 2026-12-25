# Architektur

## Vom Quelltext zur Seite

`build.mjs` hängt die Dateien aus `src/` in fester Reihenfolge zu einem Skript zusammen:

```
scenes/helpers, scenes/<id> …     SCENES: Beschreibung aller Orte
shaders                           shaders(): setzt GLSL für die aktuelle SCENE zusammen
app/*                             einmal je Seitenaufruf
async function main() { engine/* }  einmal je Szene
```

`glsl('shaders/x.glsl')` ersetzt der Build durch den Inhalt der Datei als Template-Literal. Aus demselben Skript entstehen `dist/app.js` für die Seite und `dist/Szenen.html` als Einzeldatei. `get(pfad)` in `app/setup.js` liest Daten zuerst aus einem gleichnamigen Element in der Seite (Einzeldatei) und sonst über das Netz.

## Szenenwechsel

`swap(id)` in `app/menu.js` blendet ab, ruft `quit()`, tauscht die Zeichenfläche gegen eine neue, setzt `SCENE` und startet `main()` erneut. `quit()` steht in `engine/start.js`, entfernt Listener und Intervalle, schließt den Ton und gibt den WebGL-Kontext frei. Was in `app/` steht (Ort, Wetter, Flüge, Einstellungen), bleibt erhalten.

## Ein Bild

`step(dt, now)` in `engine/loop.js` führt Zeit, Wetter, Kamera und Bewegung weiter. `draw()` in `engine/draw.js` zeichnet:

1. Sonnenschatten, nur wenn sich die Sonne bewegt hat (`sun-shadow.js`)
2. Geometrie, Boden, Meer, Schiffe, dann der Himmel nur dort, wo noch frei ist, danach Wasser, Funken, Lichthöfe und Dampf in ein HDR-Ziel mit Tiefe
3. Umgebungsverdeckung, Nebel und Wolken in halber Auflösung, dann tiefenbewusst zusammengesetzt
4. zeitliche Kantenglättung (TAA)
5. Regen und Schnee (`engine/precip.js`), bewusst nach der Glättung, damit sie scharf bleiben
6. Überstrahlen, Belichtung und Tonwerte

Spiegelungen auf nassen Flächen folgen dem Strahl durch das vorige Bild. Bleibt die Bildrate zu niedrig, senkt `loop.js` die Auflösung.

## Leichte Fassung für Handys

`app/quality.js` entscheidet: Bei „Automatisch“ bekommen Geräte ohne Maus die leichte Fassung (`LITE`), „Mobil“ erzwingt sie, die übrigen Stufen schalten sie ab. Der Wechsel baut die Szene neu auf, weil Shader und Netze verschieden sind. Die leichte Fassung

- rechnet mit weniger Pixeln und passt sie weiter nach unten an,
- berechnet Nebel, Wolken und Überstrahlen in einem Viertel statt der Hälfte der Auflösung und mit weniger Schritten,
- lässt die Umgebungsverdeckung weg und verkürzt Spiegelungen und Schattenkanten,
- nimmt für entfernte Rundteile gröbere Netze (`sets` in `geometry.js`), dazu ein gröberes Bodenraster und weniger Büsche.

Fertig übersetzte Shader kann eine Webseite nicht selbst speichern, das übernimmt gegebenenfalls der Browser. `programs.js` übergibt deshalb alle Shader auf einmal, damit der Treiber sie gleichzeitig übersetzen kann.

## Licht

Die Lampen, das Himmelslicht und das zurückgeworfene Licht sind in einem 3D-Raster vorberechnet und liegen als Atlas in `light.png`. Sechs Bilder stehen untereinander: Lampenfarbe, Lampenrichtung, Himmelsrichtung, Stärke von Himmel und Glut, die drei stärksten Lampen je Zelle und ihre Anteile. Über die Lampennummern lässt sich eine einzelne Lampe samt Lichtschein ausschalten (`lamps.js`). Die Sonne kommt live dazu.

Das Raster ist im Schacht gleichmäßig (`volume.min`, `volume.size`), an der Küste über `asinh` verzerrt, damit es in der Nähe fein und in der Ferne grob ist (`volume.warp`).

## Geometrie

`scene.json` enthält:

- `p`: Grundkörper `[Form, Material, ax,ay,az, bx,by,bz, Radius, r,g,b, Drehung, Neigung, Lampennummer, verdeckt?]`. Form 0 ist ein Quader von a bis b, 1 eine Kapsel oder ein Zylinder, 2 ein gedrehter Quader mit Mitte a und halber Größe b. Materialien: 0 Beton, 1 Metall, 2 Fenster, 3 Leuchtkörper, 4 Nasses, 6 Seil im Wind, 7 Warnleuchte, 8 Schild, 12 Lack, 13 Kabinenglas. „Verdeckt“ heißt: zählt nur noch für Kollision und Anklicken, weil ein glatter Körper ihn ersetzt.
- `s`: glatte, um eine Achse gedrehte Profile
- `m`: facettierte Körper als Dreiecke, je Teil einmal gespeichert und mit `at` an seine Plätze gesetzt (das Laufwerk der Raupe viermal)
- `g`: Höhenkarte des Bodens, falls die Szene offenes Gelände hat

Erzeugt wird das aus `tools/geometry/<id>.cpp`. Der Baukasten steht in `kit.hpp`: `box`, `cap`, `cyl`, `ob` (gedrehter Quader), `turn` (glatter Körper), `lamp` (gehört zum zuletzt gebauten Leuchtkörper). Einheit ist Meter, y zeigt nach oben. Übersetzt wird absichtlich ohne `-ffast-math`, damit dieselbe Quelle überall dieselbe Szene ergibt.

Für Körper mit schrägen Flächen gibt es `mesh.hpp`: `hull` bildet die Hülle um eine Handvoll Punkte und bricht die Kanten, `plate` stellt ein Vieleck heraus, `lathe` dreht ein Profil, `tube` legt ein Rohr. Die Raupe in `kueste_crawler.hpp` ist ganz daraus gebaut. Solche Körper kennt das Licht nicht, deshalb stehen für sie unsichtbare Quader in `S` (`ghostBox`). Leuchten bleiben gewöhnliche Grundkörper, damit man sie anklicken kann.

### Wind, Regen und Schnee

`app/wind.js` hält den Wind: `wind.x`/`wind.z` mit Böen, `wind.sx`/`wind.sz` als bisher zurückgelegter Weg der Luft, `env.wx`/`env.wz` als Mittel. Stärke, Richtung und Böen kommen von Open-Meteo oder von den Reglern. Die Himmelsrichtung wird über `SOUTH` in die Szene gedreht, genau wie die Sonne. Alles, was treibt, fragt hier: Wolken, Regen, Schnee, Dampf, Büsche.

Der Niederschlag hat drei Teile:

- **Tropfen und Flocken** (`precip.*.glsl`) liegen in drei ineinander steckenden Würfeln um die Kamera, jeder etwa dreimal so groß wie der vorige (`SHELLS`). Sie sind an der Welt verankert, nicht am Bild. Was dünner als ein Pixel wäre, wird schwächer statt breiter, was zu nah ist, wird unscharf. Licht wird je Tropfen im Vertex-Shader gerechnet, auch das von Lampen, Scheinwerfern und Taschenlampen. Tropfen zeigen das Bild hinter sich gebrochen, deshalb brauchen sie das fertige Bild als Textur.
- **Schleier** in der Ferne rechnet `sheets()` in `fog.frag.glsl` als schräge Bahnen im Dunst. `murk()` legt fest, wie stark die Sicht abnimmt, `sky.veil` einer Szene verstärkt oder dämpft das.
- **Aufschläge** (`splash.*.glsl`) gibt es nur, wo eine Szene `ground` hat.

### Fahrzeug und Spuren

`engine/rover.js` schickt das Versorgungsfahrzeug los. `terrain` teilt den Boden in Zellen und sperrt Gebäude, Gerät, Wasser, steile Stellen und alle Standpunkte. `findWay()` würfelt Ziele und Vorlieben und sucht dann einen Weg mit begrenztem Wendekreis, verteilt über viele Bilder. Zufall kommt aus `Math.random()`, keine Fahrt lässt sich vorhersagen.

Die Ketten drucken additiv in `trackMap`, dieselbe Textur, aus der `ground.frag.glsl` die Spuren liest. Rot ist der Matsch, Grün die Tiefe. Fußabdrücke gehen denselben Weg. Mehrfach befahrene Stellen sättigen sich so von selbst. Gespeichert werden die gerundeten Wege im `localStorage` unter `kaskade-spuren`, höchstens 3000. Beim Start druckt `replayRides()` sie erneut.

### Personen

`engine/people.js` steuert, wer was tut, `engine/figure.js` bewegt und zeichnet die Figuren.

- **Abläufe** sind Generatoren (`ERRANDS`): `yield` gibt die vergangenen Sekunden zurück, `yield* walkTo(…)`, `leaveHouse`, `climbIn` und die übrigen lassen sich aneinanderreihen. Ein neuer Ablauf ist eine weitere Funktion dort und ein Eintrag in `days` der Szene.
- **Der Tag** kommt aus `SCENE.crew.days`: je Dienst mehrere Varianten, Uhrzeiten um bis zu 25 Minuten verschoben. `limit()` begrenzt, wie viele gleichzeitig unterwegs sind. Bleibt es lange leer, sucht sich jemand etwas. Es gilt die Tageszeit der Szene, nicht die Uhr.
- **Ort** einer Person ist `at`: ein Gebäude, `parked`, `rover`, `away` oder `null` für draußen. `away` sind alle, die mit dem Fahrzeug fort sind. Das Fahrzeug startet nur, wenn dort ein Fahrer ist, und an Halten wartet es, bis `crewBusy()` verneint.
- **Wege zu Fuß** sucht `wayOnFoot()` auf einem Raster aus `terrainFor()`, derselben Funktion, die auch das Gelände des Fahrzeugs sperrt, nur mit anderen Maßen.
- **Figuren** bestehen aus 18 Gliedern. Die Nummern stehen in `tools/geometry/kueste_people.hpp` und `JOINT` in `figure.js` und müssen zusammenpassen. Körper, Helm, Ausrüstung, Rucksack und Werkzeug sind getrennte Teile, `FOLK` nennt ihre Reihenfolge. Stoff läuft über die Gelenke durch: Der Vertex-Shader mischt dort zwei Glieder nach der Höhe in der aufrechten Haltung. Nähte, Rippen und Falten rechnet `solid.frag.glsl` aus derselben Haltung.
- **Bewegung:** Die Füße werden aufgesetzt und bleiben stehen, bis sie wieder dran sind. Hüfte, Brust, Kopf und Hände folgen als gedämpfte Federn (`spring`), Arme und Beine ergeben sich daraus (`bend`). `POSES` nennt nur, wohin die Hände wollen.
- **Arbeit am Objekt:** `SCENE.crew.works` nennt Punkte auf echten Flächen, dazu die Richtung heraus (`n`) und die Tätigkeit. `siteAt()` rechnet daraus den Standplatz, `workHands()` führt Hände und Werkzeug genau dorthin. Wird ein Gegenstand verschoben, muss sein Punkt mit. `zone` verhindert, dass zwei an derselben Stelle arbeiten.
- **Schweißen:** `crew.arc` ist eine Punktlichtquelle für alle Shader, `crew.sparks` sind die Funken. Es ist das einzige unruhige Licht der Szene und brennt nur in kurzen Zügen.
- **Der Werkplatz** ist ein Teil in `m` ohne Grundkörper. Seine Hindernisse stehen deshalb als Linien in `SCENE.crew.yard`.
- **Licht:** Für den Boden steht jede Person als aufrechte Form in `folk[]`, Taschenlampen stehen in `tPos[]`/`tDir[]` (`common.glsl`). Auf Handys sind es weniger. Wer auf den Sitzen sitzt, wird im Glas der Kabine gerechnet (`crew` in `solid.frag.glsl`).
- **Türen** sind eigene Teile, die erst beim Öffnen gezeichnet werden. Die Wand dahinter bleibt, wie sie ist.

Steht der Betrachter im Weg, hält das Fahrzeug und fährt nach einer halben Minute zurück.

### Mountain Outpost: Innenraum, Gelände, Teleskop

- **Licht:** Das Raster umfasst nur die Station (`volume.open`). Alles außerhalb liest eine Ecke unter freiem Himmel, siehe `mapToVolume` in `shaders.js`. Deshalb dauert das Backen nur Sekunden.
- **Gelände** (`engine/land.js`, `land.*.glsl`): `land.mesas` sind Tafelberge mit Umriss und echter Wand, `crest` und `hills` formen die Berge ringsum, `pines` und `town` verteilen Bäume und Lichter. `rock.frag.glsl` malt beim Start einmal den gebrochenen Stein (Neigung, Offenheit, Ton), `land.frag.glsl` legt ihn von drei Seiten auf die Wände. `birds` setzt Möwen als Maßstab in die Ferne.
- **Weite:** Alles jenseits der eigenen Klippe und der Schüssel ist gegenüber der Vorlage unter gleichem Winkel, aber 1,8-mal so weit entfernt gebaut. `sky.rim` hellt den Himmel über dem Horizont auf, `clouds.banks` lässt die Wolken ungleich hoch steigen und legt die Täler in ihren Schatten
- **Einrichtung:** Materialien 17 bis 26 (lackierter Stahl, Nussbaum, Leder, Teppich, Papier, Kunststoff, Fels, Blatt, Estrich, Stoff) stehen in `room.glsl`. Sie kommen nur in den Shader, wenn die Szene `room` setzt.
- **Bildschirme** (`engine/displays.js`, `picture.*.glsl`): jede Anzeige ist eine kleine Zeichenfläche, die reihum neu gemalt und in einen gemeinsamen Atlas kopiert wird. `takeShot()` nimmt die Kamerabilder auf, alle zweieinhalb Sekunden eines, auf Handys nur beim Start.
- **Scheiben** (`engine/panes.js`, `pane.*.glsl`): `paneStep()` rechnet aus Wind und Neigung, wie viel Regen jede Scheibe abbekommt. Tropfen sind Linsen vor dem fertigen Bild.
- **Teleskop** (`engine/dish.js`): `SKYLIST` nennt Quellen mit Rektaszension und Deklination, `starPos()` rechnet Höhe und Richtung für Ort und Zeit der Szene.

`scene.json` hat dafür drei weitere Felder: `w` (Scheiben), `d` (Anzeigen und Papiere) und `dish` (die zwei beweglichen Teile).

## Felder einer Szene

Die Beschreibung steht in `src/scenes/<id>.js`.

| Feld | Bedeutung |
| --- | --- |
| `id`, `name`, `line`, `ui` | Kennung, Titel, Menüzeile, Beschriftung der Regler |
| `near`, `far`, `height`, `bounds` | Sichtgrenzen, Bereich des Höhenreglers, Grenzen der Kamera |
| `views`, `walk`, `inside`, `water` | Blickpunkte (der erste ist der Start), Rundgang, Innenräume, Abstand zum lautesten Wasser |
| `south` | Blickwinkel, in dem in der Szene Süden liegt. Richtet Sonne, Mond, Sterne und Flüge aus |
| `sky`, `clouds`, `air`, `glow` | Himmelslicht und Nebel, ziehende Wolken, Dunsthöhe, Licht von unten |
| `volume`, `shadow` | Raster des gebackenen Lichts, Kasten für Sonnenschatten |
| `damp`, `crust`, `rust`, `tint` | Grundnässe, Betonstruktur, Rost, Farbton |
| `falls`, `steam`, `streams` | Wasserfälle, Dampfstellen, Wasserstrahlen (optional) |
| `ground`, `tide`, `surf`, `tracks`, `rail` | Gelände und Meer, Gezeiten, Brandungsklang, Fahrspuren, Weg des nächtlichen Lichts (optional) |
| `rover` | Fahrzeug: Maßstab, Achsabstand, Spurweite, Ziele, Pausen (optional) |
| `crew` | Personen: Türen, Orte, Aussehen, Dienste und Tagesabläufe (optional, braucht `rover`) |
| `upright` | hält Senkrechte beim Hochsehen senkrecht (optional) |
| `room`, `eyes`, `pace`, `sway` | eingerichteter Innenraum, Öffnung der Augen drinnen, Gehtempo, Wiegen der Kamera (optional) |
| `land`, `dish`, `gale`, `hearth` | Bergland, Teleskop, Wind statt Wasser im Klang, Ort der Feuerstelle (optional) |

Dazu kommen fünf Funktionen in `src/scenes/<id>.glsl`: `indoor` (Innenraum), `dryRoom` (bleibt trocken), `sprayAt` (Gischt), `special` (eigene Oberflächen) und `den` (Nebeldichte).

## Eine weitere Szene

1. `tools/geometry/<id>.cpp` mit `scene()` und dem Block zum Lichtraster am Ende anlegen. `schacht.cpp` zeigt ein gleichmäßiges, `kueste.cpp` ein verzerrtes Raster mit Gelände.
2. `src/scenes/<id>.js` und `<id>.glsl` anlegen, das Raster unter `volume` übernehmen.
3. `tools/scene.sh <id> --light` ausführen.
4. `<id>` in `SCENES` in `build.mjs` eintragen.
5. In `src/style.css` das Vorschaubild ergänzen, nach dem Muster von `.p-kueste`.
6. Ein Bild rendern (`npm test -- <id> 2026-12-24T14:30Z 0`) und als `scenes/<id>/poster.jpg` ablegen. Es ist zugleich Ladebild und Standbild.

## Testen

`#test` an der Adresse hält die Zeichenschleife an und legt die inneren Funktionen auf `window.T`. Damit lassen sich Zeit, Wetter und Kamera setzen und einzelne Bilder rechnen, siehe `tests/smoke.mjs`. Die Wettercodes sind die des Auswahlfelds: `live`, `0`, `3`, `45`, `53`, `63`, `65`, `95`, `73`, `75`.
