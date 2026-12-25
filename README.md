# Szenen

Interaktive 3D-Szenen im Browser, gemacht, um sie beim Arbeiten im Hintergrund laufen zu lassen. Uhrzeit, Sonnenstand, Wetter, Wind, Gezeiten und Flugverkehr richten sich nach deinem Standort. Alles läuft in reinem WebGL 2, ohne Bibliotheken.

| Kaskade im Schacht | Türme an der Küste | Mountain Outpost |
| --- | --- | --- |
| ![Kaskade im Schacht](scenes/schacht/poster.jpg) | ![Türme an der Küste](scenes/kueste/poster.jpg) | ![Mountain Outpost](scenes/outpost/poster.jpg) |

## Bedienung

| Eingabe | Wirkung |
| --- | --- |
| Ziehen, wischen | umsehen |
| W A S D, Q und E, Umschalt | fliegen, ab und auf, schneller |
| Klick auf Lampe oder Fenster | aus- und einschalten |
| Rechtsklick, auf dem Touchscreen lange drücken | Fernglas mit Flugdaten, N springt zum nächsten Schiff |
| Zwei Finger auf- oder zuziehen | vor und zurück |
| F | Raumschiff von Hand starten |
| H | Bedienung ausblenden |

Die Leiste links oben führt zu Szenen, Positionen, Rundgang und Vollbild. Unter **Positionen** speicherst du deinen jetzigen Standpunkt unter eigenem Namen, löschst eigene wieder und blendest vorgegebene aus. Positionen und Einstellungen merkt sich der Browser. Unter **Steuerung → Hilfe** geht es zurück auf Standard, wahlweise mit oder ohne deine eigenen Positionen.

An der Küste ist ein Versorgungsfahrzeug unterwegs. Es sucht sich jede Fahrt neu aus und macht dazwischen unterschiedlich lange Pausen. Ohne Fahrer bewegt es sich nicht, bis zu drei weitere Personen fahren mit. Spuren bleiben und werden mit jeder Überfahrt tiefer, auch über das Schließen der Seite hinaus. 

Auf dem Gelände arbeiten acht Personen in Schutzanzügen. Sie haben Früh-, Tag-, Spät- oder Nachtdienst, gehen Runden, schweißen und schrauben, messen, nehmen Bodenproben, sitzen auf der Bank, schauen aufs Meer, steigen in Fahrzeuge und verschwinden in Gebäuden. Meist sind eine oder zwei draußen, nachts noch weniger. Wird es dunkel oder trüb, schalten sie Taschenlampen ein.

Im **Mountain Outpost** betreibst du ein Radioteleskop. Es folgt echten Quellen wie Cassiopeia A, dem Krebsnebel oder einem Pulsar an ihrem wahren Platz am Himmel deines Ortes und schwenkt nach einer Weile zur nächsten. Die Bildschirme zeigen, wohin es schaut, dazu Uhrzeit, Wetter, Wind und die Flüge in der Nähe. Vier Außenkameras liefern laufend neue Bilder. Die gezeigten Empfangskurven sind nachgebildet. Regen trifft die Scheiben je nach Windrichtung, läuft an ihnen herunter und trocknet wieder.

Unter „Steuerung → Szene und Licht“ lassen sich an der Küste Fahrzeug und Personen abschalten, dort verwischst du auch alle Spuren.

Mit `#szene=kueste`, `#szene=schacht` oder `#szene=outpost` an der Adresse öffnet sich direkt eine bestimmte Szene.

Handys und Tablets bekommen automatisch eine leichtere Fassung. Unter „Steuerung → Bild und Ton“ lässt sie sich mit „Mobil“ auch auf schwachen Rechnern einschalten oder mit „Hoch“ auf einem starken Tablet abschalten.

## Lokal starten

Nötig ist nur [Node.js](https://nodejs.org) ab Version 20, keine Installation von Paketen.

```sh
node build.mjs --serve
```

Danach läuft die Seite unter <http://localhost:8080> und wird bei jeder Änderung neu gebaut. Den Browser lädst du selbst neu.

`node build.mjs` ohne Zusatz baut nur den Ordner `dist/`:

- `dist/index.html` samt Dateien ist die Seite für GitHub Pages oder einen beliebigen statischen Webspace.
- `dist/Szenen.html` enthält alles in einer einzigen Datei zum Doppelklicken.

## Auf GitHub veröffentlichen

1. Auf GitHub ein leeres Repository anlegen, ohne README. Im kostenlosen Tarif muss es für GitHub Pages öffentlich sein.
2. Unter **Settings → Pages → Build and deployment → Source** den Eintrag **GitHub Actions** wählen.
3. Im Projektordner:

   ```sh
   git init -b main
   git add .
   git commit -m "Szenen"
   git remote add origin https://github.com/DEIN-NAME/DEIN-REPO.git
   git push -u origin main
   ```

Jeder Push auf `main` baut und veröffentlicht die Seite unter `https://DEIN-NAME.github.io/DEIN-REPO/`. Den Fortschritt zeigt der Reiter **Actions**. Die Einzeldatei liegt dort unter `/Szenen.html`.

Ist der erste Lauf fehlgeschlagen, weil Schritt 2 noch fehlte: Schritt 2 nachholen und den Lauf unter **Actions** neu starten.

## Aufbau

```
src/          Quelltext: app/ (Uhr, Wetter, Flüge, Menü), engine/ (3D), scenes/, shaders/
scenes/       fertige Daten je Szene: Geometrie, gebackenes Licht, Vorschaubild
assets/       Schilder und Bildschirme
tools/        C++-Quellen der Geometrie und die Lichtberechnung
tests/        Prüfung im Browser
build.mjs     baut dist/
```

Wie alles zusammenhängt und wie eine weitere Szene entsteht, steht in [docs/architektur.md](docs/architektur.md). Hinweise für Coding-Agenten stehen in [AGENTS.md](AGENTS.md), Claude Code liest sie über [CLAUDE.md](CLAUDE.md).

## Dienste und Datenschutz

Die Seite hat keinen eigenen Server. Diese Anfragen gehen direkt vom Browser der Besucher aus:

| Dienst | Wofür | Was übertragen wird |
| --- | --- | --- |
| [Open-Meteo](https://open-meteo.com/) | Wetter, Wind, Ortssuche | Koordinaten auf zwei Nachkommastellen, Suchbegriff |
| [AvioADSB](https://avioadsb.org) | Flugzeuge in der Nähe, höchstens alle sechs Minuten und 95-mal am Tag | Koordinaten auf zwei Nachkommastellen |
| [adsbdb](https://www.adsbdb.com/) | Strecke eines Fluges | Flugnummer |
| Google Fonts | Schrift Barlow Semi Condensed | nur der Abruf selbst |

Bei jeder Anfrage sieht der Dienst wie üblich auch die IP-Adresse. Der Browser fragt vor der Standortfreigabe. Wer ablehnt, bekommt einen Ort nach seiner Zeitzone. Einstellungen bleiben im `localStorage` des Browsers.

Open-Meteo und AvioADSB sind kostenlos nur für nicht kommerzielle Nutzung gedacht. Der Hinweis auf die Quellen in der Steuerung muss stehen bleiben, die Wetterdaten stehen unter CC BY 4.0, die Flugdaten unter CC BY-NC 4.0.

airplanes.live, adsb.lol, adsb.fi, adsb.one und OpenSky lassen sich aus einer Webseite nicht abrufen (Stand Dezember 2026). Sie bräuchten einen eigenen kleinen Server dazwischen.

## Lizenz

Bisher ist keine Lizenz festgelegt, damit bleiben alle Rechte beim Urheber.
