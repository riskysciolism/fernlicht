// ----- sound: a deep, even rush of water with slow swells and soft rain; no hum, no sharp highs
function noise(x, sec, pink) {
  const r = x.sampleRate,
    n = (r * sec) | 0,
    f = (r * 2) | 0,
    b = x.createBuffer(2, n, r);
  for (let c = 0; c < 2; c++) {
    const t = new Float32Array(n + f),
      d = b.getChannelData(c);
    let b0 = 0,
      b1 = 0,
      b2 = 0,
      b3 = 0,
      b4 = 0,
      b5 = 0,
      l = 0;
    for (let i = 0; i < n + f; i++) {
      const w = Math.random() * 2 - 1;
      if (pink) {
        b0 = 0.99886 * b0 + w * 0.0555179;
        b1 = 0.99332 * b1 + w * 0.0750759;
        b2 = 0.969 * b2 + w * 0.153852;
        b3 = 0.8665 * b3 + w * 0.3104856;
        b4 = 0.55 * b4 + w * 0.5329522;
        b5 = -0.7616 * b5 - w * 0.016898;
        t[i] = (b0 + b1 + b2 + b3 + b4 + b5 + w * 0.5362) * 0.11;
      } else {
        l = (l + w * 0.02) / 1.02;
        t[i] = l * 3.2;
      }
    }
    // blend the end into the start with constant power, so the loop has no seam
    for (let i = 0; i < n; i++)
      d[i] =
        i < f
          ? t[i] * Math.sin(((i / f) * Math.PI) / 2) + t[n + i] * Math.cos(((i / f) * Math.PI) / 2)
          : t[i];
  }
  return b;
}
function orchestra(x) {
  const G = v => {
      const g = x.createGain();
      g.gain.value = v;
      return g;
    },
    F = (type, f, q = 0.5) => {
      const b = x.createBiquadFilter();
      b.type = type;
      b.frequency.value = f;
      b.Q.value = q;
      return b;
    },
    chain = (...n) => n.reduce((a, b) => (a.connect(b), b));
  const brown = noise(x, 17, false),
    pink = noise(x, 13, true),
    src = (b, rate, o) => {
      const s = x.createBufferSource();
      s.buffer = b;
      s.loop = true;
      s.playbackRate.value = rate;
      s.start(0, o);
      return s;
    };
  const master = G(0),
    comp = x.createDynamicsCompressor();
  comp.threshold.value = -20;
  comp.ratio.value = 3;
  comp.attack.value = 0.08;
  comp.release.value = 0.6;
  chain(master, comp, x.destination);
  const tone = F('lowpass', 1400),
    water = G(0),
    deep = G(0.62),
    wash = G(0.6),
    rain = G(0),
    pass = G(0),
    passF = F('lowpass', 300);
  chain(src(brown, 1.25, 5), F('highpass', 45), passF, pass, master);
  chain(src(brown, 1, 0), F('highpass', 42), deep, tone);
  chain(src(pink, 0.82, 3), F('highpass', 160), F('lowpass', 1900), wash, tone);
  chain(tone, water, master);
  chain(src(pink, 0.93, 7), F('highpass', 650), F('lowpass', 4200), rain, master);
  for (const [f, g, a] of [
    [0.041, deep, 0.1],
    [0.067, wash, 0.07],
    [0.023, wash, 0.05],
  ]) {
    const o = x.createOscillator(),
      k = G(a);
    o.frequency.value = f;
    chain(o, k);
    k.connect(g.gain);
    o.start();
  }
  return {
    x,
    master,
    tone,
    water,
    rain,
    brown,
    pass,
    passF,
    set(w, r, cut, vol, t, k) {
      this.water.gain.setTargetAtTime(w, t, k);
      this.rain.gain.setTargetAtTime(r, t, k * 1.5);
      this.tone.frequency.setTargetAtTime(cut, t, k);
      this.master.gain.setTargetAtTime(vol, t, 0.8);
    },
  };
}
let au = null;
function hear() {
  if (!au) return;
  const c = S.cam,
    d = SCENE.water(c),
    be = inside(c),
    near = 14 / (d + 14),
    W = sky();
  const sw = SCENE.surf ? 0.62 + 0.42 * Math.cos(0.72 * (time + 1) - 1.9) : 1;
  au.set(
    val('stop') ? 0 : (val('flow') / 100) * (0.42 + 0.4 * near) * sw * (be ? 0.45 : 1),
    val('stop') ? 0 : W.rain * (be ? 0.05 : 0.2),
    be ? 420 : 750 + 900 * near,
    $('snd').checked ? (val('vol') / 100) ** 1.6 * 1.5 : 0,
    au.x.currentTime,
    1.2,
  );
}
{
  const h = LS.get().puffs;
  if (h != null) $('puffs').value = h;
  $('puffs').oninput = () => LS.set({ puffs: +$('puffs').value });
}
{
  const h = LS.get().sharp;
  if (h != null) $('sharp').value = h;
  $('sharp').oninput = () => LS.set({ sharp: +$('sharp').value });
}
{
  const q = LS.get().qual;
  if (q) $('qual').value = q;
  $('qual').onchange = () => {
    LS.set({ qual: $('qual').value });
    redo?.();
  };
}
{
  const v = LS.get().vol;
  if (v != null) $('vol').value = v;
  $('vol').oninput = () => {
    LS.set({ vol: +$('vol').value });
    hear();
  };
}
$('snd').onchange = () => {
  if ($('snd').checked)
    try {
      au ??= orchestra(new (window.AudioContext || webkitAudioContext)());
      au.x.resume();
    } catch (e) {
      $('snd').checked = false;
    }
  hear();
};
// keeps playing, and keeps following the weather, while the page is in the background
setInterval(hear, SCENE.surf ? 450 : 700);
if ($('snd').checked) $('snd').onchange();
