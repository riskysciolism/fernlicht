@AGENTS.md

## Zusätzlich für Claude Code

- Gemeinsame Hinweise gehören in `AGENTS.md`, damit opencode sie auch liest. Hier steht nur, was allein Claude Code betrifft.
- `scenes/*/scene.json` ist groß. Nicht vollständig lesen, sondern gezielt mit `node -e` auswerten.
- `tools/scene.sh <id> --light` läuft 10 bis 30 Minuten und gehört in den Hintergrund.
- Die Bilder aus `tests/out/` nach sichtbaren Änderungen mit dem Read-Werkzeug öffnen und beurteilen.
