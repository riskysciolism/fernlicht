// ---------- positions: the views of a scene, own ones on top; given ones can be hidden, own ones deleted ----------
const stored = () => ({ own: [], hide: [], ...LS.get().views?.[SCENE.id] });
const store = v => LS.set({ views: { ...LS.get().views, [SCENE.id]: v } });
let before = null,
  forget = 0;
function say(text, undo) {
  clearTimeout(forget);
  before = undo;
  $('vsay').textContent = text;
  $('vundo').hidden = !undo;
  forget = setTimeout(() => say('', null), 9000);
  if (!text) clearTimeout(forget);
}
$('vundo').onclick = () => {
  if (!before || before.id !== SCENE.id) return;
  store(before.v);
  say('', null);
  listPositions();
};
const here = v => Math.hypot(v.x - S.cam.x, v.y - S.cam.y, v.z - S.cam.z) < 0.6;
// the row already names the position, so its tooltip only says what happens
const ACTS = { trash: 'Löschen', hide: 'Ausblenden', show: 'Einblenden' };
function row(name, v, tool, quiet) {
  tool.dataset.tip = ACTS[tool.dataset.icon];
  const li = document.createElement('li'),
    b = document.createElement('button');
  b.type = 'button';
  b.className = 'go';
  b.textContent = name;
  if (quiet) li.className = 'quiet';
  if (here(v)) b.setAttribute('aria-current', 'true');
  b.onclick = () => {
    goTo?.(v);
    for (const q of $('vlist').querySelectorAll('[aria-current]')) q.removeAttribute('aria-current');
    b.setAttribute('aria-current', 'true');
    if (HANDHELD) openPart(null);
  };
  li.append(b, tool);
  return li;
}
function group(title, rows) {
  const h = document.createElement('h2'),
    ul = document.createElement('ul');
  h.textContent = title;
  ul.append(...rows);
  return [h, ul];
}
function listPositions() {
  const box = $('vlist'),
    v = stored(),
    given = Object.entries(SCENE.views),
    // keep the keyboard where it was when a row goes away
    at = [...box.querySelectorAll('button')].indexOf(document.activeElement);
  const change = (next, text) => {
    const was = { id: SCENE.id, v };
    store(next);
    listPositions();
    say(text, was);
  };
  const own = v.own.map(p =>
    row(
      p.name,
      { ...p, own: true },
      iconButton('trash', `„${p.name}“ löschen`, () =>
        change({ ...v, own: v.own.filter(q => q !== p) }, `„${p.name}“ gelöscht.`),
      ),
    ),
  );
  const seen = given
    .filter(([n]) => !v.hide.includes(n))
    .map(([n, q]) =>
      row(
        n,
        q,
        iconButton('hide', `„${n}“ ausblenden`, () =>
          change({ ...v, hide: [...v.hide, n] }, `„${n}“ ausgeblendet.`),
        ),
      ),
    );
  const hidden = given
    .filter(([n]) => v.hide.includes(n))
    .map(([n, q]) =>
      row(
        n,
        q,
        iconButton('show', `„${n}“ wieder einblenden`, () => {
          store({ ...v, hide: v.hide.filter(q => q !== n) });
          say('', null);
          listPositions();
        }),
        true,
      ),
    );
  const open = !!box.querySelector('details')?.open;
  box.textContent = '';
  if (own.length) box.append(...group('Eigene', own));
  if (seen.length) box.append(...group('Vorgegeben', seen));
  if (hidden.length) {
    const d = document.createElement('details'),
      s = document.createElement('summary'),
      ul = document.createElement('ul');
    d.open = open;
    s.textContent = `Ausgeblendet (${hidden.length})`;
    ul.append(...hidden);
    d.append(s, ul);
    box.append(d);
  }
  if (at >= 0) {
    const all = box.querySelectorAll('button');
    (all[Math.min(at, all.length - 1)] ?? $('vname2')).focus();
  }
}
$('vsave').onsubmit = e => {
  e.preventDefault();
  const v = stored(),
    names = v.own.map(p => p.name);
  let name = $('vname2').value.trim();
  if (!name) for (let i = 1; names.includes((name = `Position ${i}`)); i++);
  const r = (x, k) => Math.round(x * k) / k,
    c = S.cam,
    p = { name, x: r(c.x, 100), y: r(c.y, 100), z: r(c.z, 100), yaw: r(c.yaw, 1e4), pitch: r(c.pitch, 1e4) },
    i = names.indexOf(name),
    own = i < 0 ? [...v.own, p] : v.own.map((q, k) => (k === i ? p : q)),
    kept = store({ ...v, own });
  $('vname2').value = '';
  listPositions();
  say(
    !kept
      ? `„${name}“ gilt nur bis zum Schließen, dein Browser speichert hier nichts.`
      : i < 0
        ? `„${name}“ gespeichert.`
        : `„${name}“ auf die jetzige Position gesetzt.`,
    { id: SCENE.id, v },
  );
};
listPositions();
