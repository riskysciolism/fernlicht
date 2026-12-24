// ----- input
$('top').textContent = '';
{
  const b = document.createElement('button');
  b.id = 'bscene';
  b.type = 'button';
  b.textContent = 'Szenen';
  b.setAttribute('aria-expanded', 'false');
  b.setAttribute('aria-controls', 'menu');
  b.onclick = () => menu($('menu').hidden);
  $('top').append(b);
}
for (const n in VIEWS) {
  const b = document.createElement('button');
  b.textContent = n;
  b.onclick = () => go(VIEWS[n]);
  $('top').append(b);
}
{
  const b = document.createElement('button');
  b.id = 'walk';
  b.textContent = SCENE.ui.walk;
  b.onclick = () => {
    if (walk) {
      walk = null;
      return label();
    }
    tgtY = null;
    fly = null;
    vel.fill(0);
    const p = WALK[0];
    const on = () => {
      Object.assign(S.cam, look(...p, ...WALK[2]));
      walk = { s: 0 };
      label();
      cv.style.opacity = 1;
    };
    cv.style.transition = 'opacity .35s';
    cv.style.opacity = 0;
    setTimeout(on, 380);
  };
  $('bscene').after(b);
}
function label() {
  $('walk').textContent = walk ? 'Rundgang beenden' : SCENE.ui.walk;
}
function go(v) {
  if (glass.on) closeGlass();
  walk = null;
  label();
  tgtY = null;
  const a = { ...S.cam };
  delete a.cut;
  let dy = v.yaw - a.yaw;
  dy = Math.atan2(Math.sin(dy), Math.cos(dy));
  const r = Math.hypot(a.x, a.z),
    tube = inside(a) || (SCENE.id === 'schacht' && r > 57 && r < 71 && a.y > 12 && a.y < 26),
    far = Math.hypot(v.x - a.x, v.y - a.y, v.z - a.z);
  if (calm) {
    Object.assign(S.cam, v);
    return;
  }
  if ((v.cut || tube) && far > 1) {
    cv.style.transition = 'opacity .35s';
    cv.style.opacity = 0;
    setTimeout(() => {
      fly = null;
      vel.fill(0);
      walk = null;
      label();
      Object.assign(S.cam, v);
      cv.style.opacity = 1;
    }, 380);
    return;
  }
  fly = { a, dy, v, t: 0, T: Math.min(8, Math.max(2, far / 12)) };
}
const pts = new Map();
let moved = 0,
  hov = 0;
let hold = 0,
  press = 0;
cv.oncontextmenu = e => {
  e.preventDefault();
  if (e.pointerType === 'touch' || performance.now() - hold < 900) return;
  pts.clear();
  cv.classList.remove('drag');
  moved = 99;
  toggleGlass(e.clientX, e.clientY);
};
$('tag').oncontextmenu = e => e.preventDefault();
cv.onpointerdown = e => {
  if (e.button === 2) return;
  if (e.pointerType !== 'mouse') {
    const t = e.pointerId,
      x = e.clientX,
      y = e.clientY;
    clearTimeout(press);
    press = setTimeout(() => {
      if (pts.size === 1 && pts.has(t) && (moved <= 5 || (moved === 99 && pts.get(t)[2] !== 1))) {
        hold = performance.now();
        moved = 99;
        pts.clear();
        toggleGlass(x, y);
      }
    }, 520);
  }
  cv.setPointerCapture(e.pointerId);
  pts.set(e.pointerId, [e.clientX, e.clientY]);
  moved = e.pointerType !== 'mouse' && document.body.classList.contains('idle') ? 99 : 0;
  cv.focus({ preventScroll: true });
  cv.classList.add('drag');
};
cv.onpointermove = e => {
  lastIn = performance.now();
  const p = pts.get(e.pointerId);
  if (!p) {
    if (e.pointerType === 'mouse' && lastIn - hov > 90) {
      hov = lastIn;
      cv.classList.toggle('hit', !!pick(e.clientX, e.clientY));
    }
    return;
  }
  const dx = e.clientX - p[0],
    dy = e.clientY - p[1];
  if (pts.size === 2) {
    const [o] = [...pts].filter(q => q[0] !== e.pointerId),
      d0 = Math.hypot(p[0] - o[1][0], p[1] - o[1][1]),
      d1 = Math.hypot(e.clientX - o[1][0], e.clientY - o[1][1]);
    push(0, 0, (d1 - d0) * 0.06);
    moved = 99;
  } else {
    moved += Math.abs(dx) + Math.abs(dy);
    if (Math.abs(dx) + Math.abs(dy) > 3) clearTimeout(press);
    if (moved > 5) {
      fly = null;
      glass.aim = null;
      if (air.track) {
        glass.freed = air.track;
        air.track = null;
      }
      const k = ((B.ty * 2) / cv.clientHeight) * 0.9;
      S.cam.yaw -= dx * k;
      S.cam.pitch = Math.max(-1.5, Math.min(1.5, S.cam.pitch + dy * k));
    }
  }
  p[0] = e.clientX;
  p[1] = e.clientY;
};
cv.ondblclick = e => {
  const g = !glass.on && gazed();
  if (g) {
    openGlass(e.clientX, e.clientY);
    lock(g);
  }
};
cv.onpointerup = cv.onpointercancel = e => {
  if (e.button === 2) return;
  clearTimeout(press);
  const was = pts.delete(e.pointerId);
  cv.classList.remove('drag');
  if (was && e.type === 'pointerup' && moved <= 5) {
    if (glass.on) return glassClick(e.clientX, e.clientY);
    const p = pick(e.clientX, e.clientY);
    if (p) {
      toggle(p, p.lit === false);
      S.off = prims.flatMap((q, i) => (q.lit === false ? [i] : []));
    }
  }
};
const push = (r, u, f) => {
  for (let i = 0; i < 3; i++) vel[i] += (B.r[i] * r + B.f[i] * f) * 1;
  vel[1] += u;
  fly = null;
};
cv.addEventListener(
  'wheel',
  e => {
    e.preventDefault();
    if (glass.on) {
      zoomTo = Math.max(
        2,
        Math.min(90, zoomTo * Math.exp(-Math.max(-120, Math.min(120, e.deltaY)) * 0.0018)),
      );
      return;
    }
    push(0, 0, -Math.max(-60, Math.min(60, e.deltaY)) * 0.11);
  },
  { passive: false },
);
const KM = { arrowup: 'w', arrowdown: 's', arrowleft: 'a', arrowright: 'd' },
  key = e => {
    const k = e.key.toLowerCase();
    return KM[k] || k;
  };
addEventListener('keydown', e => {
  if (e.ctrlKey || e.metaKey || e.altKey || e.target.type === 'text' || e.target.tagName === 'SELECT') return;
  const k = key(e);
  keys.shift = e.shiftKey;
  if (/^[hH]$/.test(e.key)) document.body.classList.toggle('bare');
  if (e.target.type === 'range' && KM[e.key.toLowerCase()]) return;
  if (k === 'f' && !e.repeat) {
    if (air.mode !== 'off') byHand();
    return;
  }
  if (k === 'z' && !e.repeat) {
    toggleGlass();
    return;
  }
  if (e.key === 'Escape' && glass.on) {
    closeGlass();
    return;
  }
  if (k === 'n' && glass.on && !e.repeat) {
    nextShip();
    return;
  }
  if ('wasdqe'.includes(k) && k.length === 1) {
    keys[k] = 1;
    fly = null;
    e.preventDefault();
  }
});
addEventListener('keyup', e => {
  keys[key(e)] = 0;
  keys.shift = e.shiftKey;
});
addEventListener('blur', () => {
  for (const k in keys) keys[k] = 0;
});
for (const b of document.querySelectorAll('#pad button')) {
  b.onpointerdown = e => {
    b.setPointerCapture(e.pointerId);
    keys[b.dataset.k] = 1;
    fly = null;
  };
  b.onpointerup = b.onpointercancel = () => (keys[b.dataset.k] = 0);
  b.oncontextmenu = e => e.preventDefault();
  b.onclick = e => {
    if (!e.detail) {
      const k = b.dataset.k;
      push(0, k === 'e' ? 8 : k === 'q' ? -8 : 0, k === 'w' ? 8 : k === 's' ? -8 : 0);
    }
  };
}
$('dep').min = SCENE.height[0];
$('dep').max = SCENE.height[1];
$('dep').oninput = () => {
  fly = null;
  tgtY = +$('dep').value;
};
{
  const b = document.createElement('button');
  b.textContent = 'Vollbild';
  b.onclick = () => {
    const d = document;
    (d.fullscreenElement ? d.exitFullscreen() : d.documentElement.requestFullscreen?.())?.catch?.(() => {});
  };
  if (document.documentElement.requestFullscreen) $('top').append(b);
}
const panel = v => {
  document.body.classList.toggle('open', v);
  $('deep').style.visibility = v ? 'hidden' : '';
  $('pan').hidden = !v;
  $('open').hidden = v;
};
$('shut').onclick = () => {
  panel(false);
  $('open').focus();
};
$('open').onclick = () => {
  panel(true);
  $('shut').focus();
};
panel(false);
