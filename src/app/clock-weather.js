// ---------- clock, sun and weather of the place ----------
// where south lies in the scene, as a view angle: 0 looks over the dam, negative turns towards the far end of the wall
let SOUTH = SCENE.south;
const SUN = 36;
const env = {
  soft: 0,
  moon: false,
  mo: null,
  sd: [0, 1, 0],
  sc: [0, 0, 0],
  az: 0,
  cloud: 0.4,
  rain: 0,
  snow: 0,
  warm: 0,
  mist: 1,
  flash: 0,
  wx: 1.5,
  wz: 0.8,
  tint: [0.47, 0.76, 0.84],
  alt: 20,
};
// everything the visitor sets, under one key; lives in memory only where the browser refuses to store
const LS = {
  mem: {},
  kept: true,
  get() {
    try {
      return (LS.kept && JSON.parse(localStorage.getItem('kaskade'))) || LS.mem;
    } catch {
      return LS.mem;
    }
  },
  // true if it was really written
  set(o) {
    LS.mem = { ...LS.get(), ...o };
    try {
      localStorage.setItem('kaskade', JSON.stringify(LS.mem));
      LS.kept = true;
    } catch {
      LS.kept = false;
    }
    return LS.kept;
  },
  clear() {
    LS.mem = {};
    try {
      localStorage.removeItem('kaskade');
    } catch {}
  },
};
const myTz = Intl.DateTimeFormat().resolvedOptions().timeZone || 'UTC';
let place = null,
  met = null,
  stamp = () => Date.now(),
  nextBolt = 0;
const NAMES = {
  0: 'klar',
  1: 'überwiegend klar',
  2: 'teils bewölkt',
  3: 'bedeckt',
  45: 'Nebel',
  48: 'Reifnebel',
  51: 'leichter Niesel',
  53: 'Nieselregen',
  55: 'dichter Niesel',
  56: 'gefrierender Niesel',
  57: 'gefrierender Niesel',
  61: 'leichter Regen',
  63: 'Regen',
  65: 'starker Regen',
  66: 'gefrierender Regen',
  67: 'gefrierender Regen',
  71: 'leichter Schneefall',
  73: 'Schneefall',
  75: 'starker Schneefall',
  77: 'Schneegriesel',
  80: 'leichte Schauer',
  81: 'Regenschauer',
  82: 'heftige Schauer',
  85: 'Schneeschauer',
  86: 'starke Schneeschauer',
  95: 'Gewitter',
  96: 'Gewitter mit Hagel',
  97: 'starkes Gewitter',
  99: 'Gewitter mit Hagel',
};
const RAIN = {
    51: 0.22,
    53: 0.32,
    55: 0.45,
    56: 0.25,
    57: 0.45,
    61: 0.42,
    63: 0.7,
    65: 1,
    66: 0.45,
    67: 0.9,
    80: 0.45,
    81: 0.7,
    82: 1,
    95: 0.85,
    96: 0.9,
    97: 1,
    99: 1,
  },
  SNOW = { 71: 0.45, 73: 0.7, 75: 1, 77: 0.4, 85: 0.6, 86: 1 },
  CLOUD = { 0: 0.03, 1: 0.2, 2: 0.5 };
function sky() {
  const w = $('wx').value;
  const live = w === 'live',
    code = live ? met?.code : +w;
  if (code === undefined || code === null) return { cloud: 0.4, rain: 0, snow: 0, mist: 1, storm: false };
  const rain = RAIN[code] || 0,
    snow = SNOW[code] || 0,
    fog = code === 45 || code === 48;
  let cloud = CLOUD[code] ?? 1;
  if (live && code < 3 && met.cloud != null) cloud = met.cloud / 100;
  return {
    cloud,
    rain,
    snow,
    storm: code >= 95,
    mist: fog ? 2.7 : snow ? 1.35 : rain ? 1.15 + rain * 0.25 : 0.8 + 0.2 * cloud,
  };
}
// height of the sun above the horizon and its bearing from south, west positive, in degrees
function sunPos(ms, lat, lon) {
  const r = Math.PI / 180,
    d = ms / 864e5 - 10957.5,
    g = (357.529 + 0.98560028 * d) * r,
    l = (280.459 + 0.98564736 * d + 1.915 * Math.sin(g) + 0.02 * Math.sin(2 * g)) * r,
    e = 23.439 * r,
    ra = Math.atan2(Math.cos(e) * Math.sin(l), Math.cos(l)),
    dec = Math.asin(Math.sin(e) * Math.sin(l)),
    h = ((18.697374558 + 24.06570982441908 * d) * 15 + lon) * r - ra;
  return {
    alt: Math.asin(Math.sin(lat * r) * Math.sin(dec) + Math.cos(lat * r) * Math.cos(dec) * Math.cos(h)) / r,
    az: Math.atan2(Math.sin(h), Math.cos(h) * Math.sin(lat * r) - Math.tan(dec) * Math.cos(lat * r)) / r,
  };
}
const ramp = (a, b, x) => {
  x = Math.max(0, Math.min(1, (x - a) / (b - a)));
  return x * x * (3 - 2 * x);
};
// the moon: height, bearing from south, lit share
function moonPos(ms, lat, lon) {
  const r = Math.PI / 180,
    d = ms / 864e5 - 10957.5,
    M = (134.963 + 13.064993 * d) * r,
    l = (218.316 + 13.176396 * d + 6.289 * Math.sin(M)) * r,
    b = 5.128 * Math.sin((93.272 + 13.22935 * d) * r) * r,
    e = 23.439 * r,
    ra = Math.atan2(Math.sin(l) * Math.cos(e) - Math.tan(b) * Math.sin(e), Math.cos(l)),
    dec = Math.asin(Math.sin(b) * Math.cos(e) + Math.cos(b) * Math.sin(e) * Math.sin(l)),
    h = ((18.697374558 + 24.06570982441908 * d) * 15 + lon) * r - ra;
  const g = (357.529 + 0.98560028 * d) * r,
    sl = (280.459 + 0.98564736 * d + 1.915 * Math.sin(g)) * r;
  return {
    alt: Math.asin(Math.sin(lat * r) * Math.sin(dec) + Math.cos(lat * r) * Math.cos(dec) * Math.cos(h)) / r,
    az: Math.atan2(Math.sin(h), Math.cos(h) * Math.sin(lat * r) - Math.tan(dec) * Math.cos(lat * r)) / r,
    lit: (1 - Math.cos(b) * Math.cos(l - sl)) / 2,
  };
}
const zone = () => met?.tz || place?.tz || myTz;
const off = (ms, tz) => {
  const p = Object.fromEntries(
    new Intl.DateTimeFormat('en-US', {
      timeZone: tz,
      hourCycle: 'h23',
      year: 'numeric',
      month: 'numeric',
      day: 'numeric',
      hour: 'numeric',
      minute: 'numeric',
    })
      .formatToParts(new Date(ms))
      .map(x => [x.type, +x.value]),
  );
  return Date.UTC(p.year, p.month - 1, p.day, p.hour, p.minute) - Math.floor(ms / 6e4) * 6e4;
};
// the moment the sky of the scene shows: now, or the time of day and season set by hand
let simKey = '',
  simMs = 0;
function moment() {
  if ($('live').checked) return stamp();
  const tz = zone(),
    y = new Date(stamp()).getUTCFullYear(),
    k = [tz, y, $('doy').value, $('tod').value].join();
  if (k !== simKey) {
    simKey = k;
    const u = Date.UTC(y, 0, +$('doy').value, 0, +$('tod').value);
    simMs = u - off(u - off(u, tz), tz);
  }
  return simMs;
}
const WIND = ['Süden', 'Südwesten', 'Westen', 'Nordwesten', 'Norden', 'Nordosten', 'Osten', 'Südosten'];
let sunAt = 0,
  sunOf = '';
function sunNow() {
  const p = place || { lat: 50, lon: -new Date(stamp()).getTimezoneOffset() / 4 },
    ms = moment(),
    q = sunPos(ms, p.lat, p.lon),
    mo = moonPos(ms, p.lat, p.lon),
    live = $('live').checked;
  env.alt = q.alt;
  env.az = q.az;
  const tz = zone(),
    k = Math.floor(ms / 6e4) + tz + p.lat + live;
  if (k !== sunOf) {
    sunOf = k;
    const l = new Date(ms + off(ms, tz));
    if (live) {
      $('tod').value = l.getUTCHours() * 60 + l.getUTCMinutes();
      $('doy').value = Math.round(
        (Date.UTC(l.getUTCFullYear(), l.getUTCMonth(), l.getUTCDate()) - Date.UTC(l.getUTCFullYear(), 0, 0)) /
          864e5,
      );
    }
    $('todv').textContent = `${l.getUTCHours()}:${String(l.getUTCMinutes()).padStart(2, '0')}`;
    $('doyv').textContent = l.toLocaleDateString('de-DE', {
      timeZone: 'UTC',
      day: 'numeric',
      month: 'short',
    });
    const a = Math.round(Math.abs(q.alt));
    $('sunT').textContent =
      q.alt > -0.8
        ? 'Sonne ' + a + '° hoch im ' + WIND[(Math.round(q.az / 45) + 8) % 8]
        : 'Sonne ' +
          a +
          '° unter dem Horizont. ' +
          (mo.alt > 0
            ? 'Mond ' +
              Math.round(mo.alt) +
              '° hoch im ' +
              WIND[(Math.round(mo.az / 45) + 8) % 8] +
              ', zu ' +
              Math.round(mo.lit * 100) +
              ' % beleuchtet'
            : 'Mond nicht am Himmel');
  }
  // after sunset the glow comes from where the sun went down, later the moon takes over
  env.mo = mo;
  env.moon = q.alt < -7.5;
  const A = env.moon ? mo.az : q.az,
    H = env.moon ? Math.max(4, mo.alt) : q.alt >= 4 ? q.alt : q.alt >= 0 ? 4 : 4 + Math.min(11, -q.alt * 1.7),
    r = Math.PI / 180,
    y = (SOUTH + A) * r,
    e = H * r;
  env.sd = [Math.sin(y) * Math.cos(e), Math.sin(e), Math.cos(y) * Math.cos(e)];
  return ramp(-9, 6, q.alt);
}
const note = t => ($('note').textContent = t);
let shownC = '';
function clock() {
  const tz = zone(),
    // always the real time; the sliders only move the light of the scene
    d = new Date(stamp()),
    f = o => new Intl.DateTimeFormat('de-DE', { timeZone: tz, ...o }).format(d);
  const t = f({ hour: '2-digit', minute: '2-digit', hour12: false }),
    dt = f({ weekday: 'long', day: 'numeric', month: 'long' });
  const wv = $('wx').value;
  const w =
    wv !== 'live'
      ? NAMES[wv].replace(/^./, c => c.toUpperCase()) + ', eingestellt'
      : [place?.name, met && Math.round(met.temp) + ' °C', met && NAMES[met.code]]
          .filter(Boolean)
          .join(', ')
          .replace(/-(?=\d)/, '−');
  $('pname').textContent = place?.name ?? 'noch keiner';
  const k = t + dt + w;
  if (k === shownC) return;
  shownC = k;
  $('ct').textContent = t;
  $('ct').dateTime = t;
  $('cd').textContent = dt;
  $('cw').textContent = w;
}
const ask = async u => {
  const c = new AbortController(),
    t = setTimeout(() => c.abort(), 12000);
  try {
    const r = await fetch(u, { signal: c.signal });
    if (!r.ok) throw Error(r.status);
    return await r.json();
  } finally {
    clearTimeout(t);
  }
};
let turn = 0;
async function weather() {
  if (!place) return;
  const me = ++turn;
  try {
    const j = await ask(
      `https://api.open-meteo.com/v1/forecast?latitude=${place.lat}&longitude=${place.lon}&current=temperature_2m,weather_code,cloud_cover,wind_speed_10m,wind_direction_10m,wind_gusts_10m&wind_speed_unit=ms&timezone=auto`,
    );
    if (me !== turn) return;
    const c = j.current;
    met = { temp: c.temperature_2m, code: c.weather_code, cloud: c.cloud_cover, tz: j.timezone };
    if (c.wind_speed_10m != null && c.wind_direction_10m != null)
      met.wind = {
        v: c.wind_speed_10m,
        from: c.wind_direction_10m,
        gust: c.wind_gusts_10m ?? c.wind_speed_10m * 1.4,
      };
    note(
      'Wetter von ' +
        new Intl.DateTimeFormat('de-DE', { hour: '2-digit', minute: '2-digit', timeZone: met.tz }).format(
          new Date(stamp()),
        ) +
        ' Uhr',
    );
  } catch (e) {
    if (me === turn)
      note(met ? 'Wetter gerade nicht erreichbar, letzter Stand bleibt.' : 'Wetter gerade nicht erreichbar.');
  }
  clock();
}
const find = async (q, n = 1) =>
  (
    await ask(
      'https://geocoding-api.open-meteo.com/v1/search?count=' +
        n +
        '&language=de&name=' +
        encodeURIComponent(q),
    )
  ).results?.[0];
function setPlace(p) {
  place = p;
  met = null;
  turn++;
  for (const [h, a] of air.list) if (!a.local) air.list.delete(h);
  setTimeout(poll, 300);
  clock();
  return weather();
}
async function guess() {
  const c = myTz.split('/').pop().replace(/_/g, ' ');
  try {
    const r = await find(c);
    if (r && !place) {
      await setPlace({ lat: r.latitude, lon: r.longitude, name: r.name, tz: myTz });
      return r.name;
    }
  } catch {}
  return null;
}
function locate(first) {
  note('Standort wird abgefragt');
  const no = async why => {
    if (first) {
      const n = await guess();
      if (n) note(why + ' Ort nach deiner Zeitzone gewählt.');
      else note(why + ' Gib einen Ort ein.');
    } else note(why + ' Gib einen Ort ein.');
  };
  if (!navigator.geolocation) return no('Kein Standort verfügbar.');
  navigator.geolocation.getCurrentPosition(
    p => {
      LS.set({ place: null });
      setPlace({
        lat: +p.coords.latitude.toFixed(2),
        lon: +p.coords.longitude.toFixed(2),
        name: 'Dein Standort',
        tz: myTz,
      });
    },
    () => no('Standort nicht freigegeben.'),
    { timeout: 15000, maximumAge: 6e5 },
  );
}
