// ---------- icons: 24 x 24, drawn with the text colour ----------
const ICONS = {
  scenes:
    '<rect x="3" y="5" width="18" height="14" rx="1.5"/><path d="m3 16 5-5 4 4 3-3 6 5"/><circle cx="15.5" cy="9" r="1.2"/>',
  views:
    '<path d="M12 21s-6.5-6-6.5-11a6.5 6.5 0 0 1 13 0c0 5-6.5 11-6.5 11Z"/><circle cx="12" cy="10" r="2.3"/>',
  walk: '<circle cx="6" cy="18.5" r="2"/><circle cx="18" cy="5.5" r="2"/><path d="M8 18.5h7.5a3.25 3.25 0 0 0 0-6.5h-7a3.25 3.25 0 0 1 0-6.5H16"/>',
  full: '<path d="M4 9V4h5M15 4h5v5M20 15v5h-5M9 20H4v-5"/>',
  small: '<path d="M9 4v5H4M20 9h-5V4M15 20v-5h5M4 15h5v5"/>',
  settings:
    '<path d="M4 7h9M17 7h3M4 17h3M11 17h9"/><circle cx="15" cy="7" r="2"/><circle cx="9" cy="17" r="2"/>',
  sky: '<circle cx="8.5" cy="8.5" r="3"/><path d="M8.5 2.5v1.2M2.5 8.5h1.2M4.3 4.3l.8.8M12.7 4.3l-.8.8M4.3 12.7l.8-.8"/><path d="M10 19.5h7.5a3.5 3.5 0 0 0 .4-7 5 5 0 0 0-9.4 1.6A2.8 2.8 0 0 0 10 19.5Z"/>',
  land: '<path d="M3 15.5c2 0 2 1.5 4.5 1.5s2.5-1.5 4.5-1.5 2 1.5 4.5 1.5 2.5-1.5 4.5-1.5M3 20c2 0 2 1 4.5 1s2.5-1 4.5-1 2 1 4.5 1 2.5-1 4.5-1"/><path d="M7 12.5V4h4v8.5M14 12.5V7h3.5v5.5"/>',
  air: '<path d="m3 13.5 18-8-6.5 15-3-6.5Z"/><path d="m11.5 14 4-4"/>',
  media:
    '<rect x="3" y="4.5" width="18" height="12" rx="1.5"/><path d="M8.5 20h7M12 16.5V20"/><path d="M8 10.5v1M11 8.5v4M14 9.5v2.5M17 10.5v1"/>',
  help: '<circle cx="12" cy="12" r="9"/><path d="M9.5 9.5a2.5 2.5 0 1 1 3.7 2.2c-.8.5-1.2 1-1.2 1.8"/><path d="M12 16.7v.1"/>',
  close: '<path d="m6 6 12 12M18 6 6 18"/>',
  trash: '<path d="M4.5 7h15M9.5 7V4.5h5V7M6.5 7l1 12.5h9l1-12.5M10.3 11v5M13.7 11v5"/>',
  hide: '<path d="M2.5 12S6 5.5 12 5.5 21.5 12 21.5 12 18 18.5 12 18.5 2.5 12 2.5 12Z"/><circle cx="12" cy="12" r="2.8"/>',
  show: '<path d="M4 4l16 16M9.9 5.7A9.5 9.5 0 0 1 12 5.5c6 0 9.5 6.5 9.5 6.5a17 17 0 0 1-3 3.7M6.3 7.8A16.5 16.5 0 0 0 2.5 12S6 18.5 12 18.5a9 9 0 0 0 4-.9M9.9 10.1a2.8 2.8 0 0 0 3.9 3.9"/>',
};
function setIcon(button, name) {
  if (button.dataset.icon === name) return;
  button.dataset.icon = name;
  button.innerHTML = `<svg viewBox="0 0 24 24" aria-hidden="true">${ICONS[name]}</svg>`;
}
// the label is read out, shown as a tooltip on hover and, where there is no hover, in short below the icon
function setTip(button, text, short = text) {
  button.setAttribute('aria-label', text);
  button.dataset.tip = text;
  button.dataset.short = short;
}
function iconButton(name, text, action) {
  const b = document.createElement('button');
  b.type = 'button';
  b.className = 'icon';
  setIcon(b, name);
  setTip(b, text);
  b.onclick = action;
  return b;
}
