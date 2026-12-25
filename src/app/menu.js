// ---------- changing the scene: fade out, tear the old one down, build the new one on a fresh canvas ----------
function dress() {
  document.title = SCENE.name;
  $('lflow').textContent = SCENE.ui.flow ?? '';
  $('lflow').parentElement.hidden = !SCENE.ui.flow;
  $('ldep').textContent = SCENE.ui.depth;
  $('dep').setAttribute('aria-label', SCENE.ui.depth);
  cv.setAttribute('aria-label', SCENE.ui.aria);
  $('stage').className = 'p-' + SCENE.id;
  $('tides').hidden = !SCENE.tide;
  $('rovers').hidden = !SCENE.rover;
  if (!SCENE.tide) $('cs').textContent = '';
  tKey = '';
  if (SCENE.tide) tideNow = levelOf(pull(stamp()));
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
    if (q.wip) {
      const w = document.createElement('em');
      w.textContent = q.wip;
      b.append(w);
    }
    b.onclick = () => swap(q.id);
    m.append(b);
  }
}
// ---------- the bar: one button per part; scenes and positions open below it, one at a time ----------
const PARTS = { menu: 'bscene', views: 'bviews' };
function openPart(id) {
  for (const [part, button] of Object.entries(PARTS)) {
    $(part).hidden = part !== id;
    $(button).setAttribute('aria-expanded', part === id);
  }
  document.body.classList.toggle('part', !!id);
  if (id === 'views') listPositions();
}
for (const [part, button] of Object.entries(PARTS))
  $(button).onclick = () => openPart($(part).hidden ? part : null);
setIcon($('bscene'), 'scenes');
setTip($('bscene'), 'Szenen');
setIcon($('bviews'), 'views');
setTip($('bviews'), 'Positionen');
setIcon($('walk'), 'walk');
setIcon($('open'), 'settings');
setTip($('open'), 'Steuerung');
setIcon($('shut'), 'close');
setIcon($('vshut'), 'close');
$('walk').onclick = () => {
  if (HANDHELD) openPart(null);
  tour?.();
};
$('vshut').onclick = () => {
  openPart(null);
  $('bviews').focus();
};
{
  const d = document,
    full = () => {
      setIcon($('bfull'), d.fullscreenElement ? 'small' : 'full');
      setTip($('bfull'), d.fullscreenElement ? 'Vollbild beenden' : 'Vollbild', 'Vollbild');
    };
  $('bfull').hidden = !d.documentElement.requestFullscreen;
  $('bfull').onclick = () =>
    (d.fullscreenElement ? d.exitFullscreen() : d.documentElement.requestFullscreen())?.catch?.(() => {});
  d.addEventListener('fullscreenchange', full);
  full();
}
let swapping = false;
// again: the same scene once more, from where the viewer stands
async function swap(id, again = false) {
  openPart(null);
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
      S.off = lampsOff(id).off;
      S.cam = { ...Object.values(VIEWS)[0] };
    }
    air.track = null;
    LS.set({ scene: id });
    dress();
    say('', null);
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
  const open = Object.keys(PARTS).find(id => !$(id).hidden);
  if (e.key === 'Escape' && open) {
    openPart(null);
    $(PARTS[open]).focus();
  }
});
addEventListener(
  'pointerdown',
  e => {
    if (!$('menu').hidden && !e.target.closest?.('#menu,#top')) openPart(null);
  },
  { passive: true },
);
dress();
S.off = lampsOff(SCENE.id).off;
