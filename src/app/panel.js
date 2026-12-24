// ---------- the settings: a fixed head with the close button, one part at a time, controls only where they do something ----------
const TABS = [
  ['sky', 'Himmel und Wetter', 'Himmel'],
  ['land', 'Szene und Licht', 'Szene'],
  ['air', 'Flugverkehr', 'Flüge'],
  ['media', 'Bild und Ton', 'Bild, Ton'],
  ['help', 'Hilfe und Zurücksetzen', 'Hilfe'],
];
function openTab(id) {
  if (!TABS.some(t => t[0] === id)) id = TABS[0][0];
  for (const b of $('tabs').children) {
    const on = b.dataset.icon === id;
    b.setAttribute('aria-selected', on);
    b.tabIndex = on ? 0 : -1;
    if (on) $('title').textContent = b.dataset.tip;
  }
  for (const p of $('pbody').children) p.hidden = p.dataset.tab !== id;
  $('pbody').scrollTop = 0;
}
for (const [id, text, short] of TABS) {
  const b = iconButton(id, text, () => {
    openTab(id);
    LS.set({ tab: id });
  });
  setTip(b, text, short);
  b.setAttribute('role', 'tab');
  $('tabs').append(b);
}
$('tabs').onkeydown = e => {
  const step = { ArrowRight: 1, ArrowLeft: -1 }[e.key];
  if (!step) return;
  e.preventDefault();
  e.stopPropagation();
  const all = [...$('tabs').children],
    b = all[(all.indexOf(document.activeElement) + step + all.length) % all.length];
  b.click();
  b.focus();
};
openTab(LS.get().tab);

const panelOpen = () => !$('pan').hidden;
function panel(v) {
  document.body.classList.toggle('open', v);
  $('deep').style.visibility = v ? 'hidden' : '';
  $('pan').hidden = !v;
  $('open').hidden = v;
}
$('open').onclick = () => {
  panel(true);
  $('shut').focus();
};
$('shut').onclick = () => {
  panel(false);
  $('open').focus();
};
panel(false);

// data-if="id:value,value" shows a part only while that control has one of these values
function fitPanel() {
  for (const e of document.querySelectorAll('[data-if]')) {
    const [id, values] = e.dataset.if.split(':'),
      v = readControl($(id));
    e.hidden = !values.split(',').includes(v === true ? 'on' : v === false ? 'off' : v);
  }
}
fitPanel();

const editPlace = v => {
  $('pform').hidden = !v;
  $('pedit').textContent = v ? 'Abbrechen' : 'Ändern';
  $('pedit').setAttribute('aria-expanded', v);
};
$('pedit').onclick = () => {
  editPlace($('pform').hidden);
  if (!$('pform').hidden && !HANDHELD) $('city').focus();
};
