// ---------- changing the scene: fade out, tear the old one down, build the new one on a fresh canvas ----------
function dress() {
  document.title = SCENE.name;
  $('title').textContent = SCENE.name;
  $('lflow').textContent = SCENE.ui.flow;
  $('ldep').textContent = SCENE.ui.depth;
  $('dep').setAttribute('aria-label', SCENE.ui.depth);
  cv.setAttribute('aria-label', SCENE.ui.aria);
  $('stage').className = 'p-' + SCENE.id;
  $('tides').hidden = !SCENE.tide;
  if (!SCENE.tide) $('cs').textContent = '';
  tKey = '';
  if (SCENE.tide) tideNow = levelOf(pull(moment()));
  $('vname').textContent = SCENE.name;
  const m = $('menu');
  m.textContent = '';
  for (const q of Object.values(SCENES)) {
    const b = document.createElement('button'),
      i = document.createElement('span'),
      n = document.createElement('b'),
      l = document.createElement('small');
    b.type = 'button';
    i.className = 'p-' + q.id;
    n.textContent = q.name;
    l.textContent = q.line;
    if (q === SCENE) b.setAttribute('aria-current', 'true');
    b.append(i, n, l);
    b.onclick = () => swap(q.id);
    m.append(b);
  }
}
const menu = v => {
  $('menu').hidden = !v;
  $('menu').style.top = v && innerWidth > 560 ? $('top').getBoundingClientRect().bottom + 8 + 'px' : '';
  $('bscene')?.setAttribute('aria-expanded', v);
};
let swapping = false;
// again: the same scene once more, from where the viewer stands
async function swap(id, again = false) {
  menu(false);
  if (swapping || (SCENE.id === id && !again)) return;
  swapping = true;
  $('vname').textContent = SCENES[id].name;
  document.body.classList.add('swap');
  await new Promise(r => setTimeout(r, calm ? 50 : 620));
  try {
    quit?.();
    const n = cv.cloneNode(false);
    n.className = '';
    n.removeAttribute('style');
    cv.replaceWith(n);
    cv = n;
    SCENE = SCENES[id];
    VIEWS = SCENE.views;
    WALK = SCENE.walk;
    SOUTH = SCENE.south;
    walk = fly = null;
    tgtY = null;
    vel.fill(0);
    if (!again) {
      S.off = [];
      S.cam = { ...Object.values(VIEWS)[0] };
    }
    air.track = null;
    LS.set({ scene: id });
    dress();
    sunOf = '';
    await main();
  } catch (e) {
    console.error(e);
    fail('Die Szene konnte nicht starten. Lade die Seite neu.');
  }
  swapping = false;
  document.body.classList.remove('swap');
}
addEventListener('keydown', e => {
  if (e.key === 'Escape' && !$('menu').hidden) {
    menu(false);
    $('bscene')?.focus();
  }
});
addEventListener(
  'pointerdown',
  e => {
    if (!$('menu').hidden && !e.target.closest?.('#menu,#bscene')) menu(false);
  },
  { passive: true },
);
dress();
