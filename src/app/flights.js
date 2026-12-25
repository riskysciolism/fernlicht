// ---------- air traffic: real flights become spaceships ----------
const SHIP = {
  wide: 'Sternenkreuzer',
  narrow: 'Linienschiff',
  regio: 'Zubringer',
  jet: 'Gleiter',
  light: 'Späher',
  heli: 'Schweber',
  mil: 'Wächter',
  cargo: 'Frachter',
};
const MODEL = {
  A19N: 'Airbus A319neo',
  A20N: 'Airbus A320neo',
  A21N: 'Airbus A321neo',
  A318: 'Airbus A318',
  A319: 'Airbus A319',
  A320: 'Airbus A320',
  A321: 'Airbus A321',
  A332: 'Airbus A330-200',
  A333: 'Airbus A330-300',
  A338: 'Airbus A330-800neo',
  A339: 'Airbus A330-900neo',
  A343: 'Airbus A340-300',
  A346: 'Airbus A340-600',
  A359: 'Airbus A350-900',
  A35K: 'Airbus A350-1000',
  A388: 'Airbus A380',
  A306: 'Airbus A300-600',
  BCS1: 'Airbus A220-100',
  BCS3: 'Airbus A220-300',
  B737: 'Boeing 737-700',
  B738: 'Boeing 737-800',
  B739: 'Boeing 737-900',
  B37M: 'Boeing 737 MAX 7',
  B38M: 'Boeing 737 MAX 8',
  B39M: 'Boeing 737 MAX 9',
  B744: 'Boeing 747-400',
  B748: 'Boeing 747-8',
  B752: 'Boeing 757-200',
  B763: 'Boeing 767-300',
  B772: 'Boeing 777-200',
  B77L: 'Boeing 777F',
  B77W: 'Boeing 777-300ER',
  B788: 'Boeing 787-8',
  B789: 'Boeing 787-9',
  B78X: 'Boeing 787-10',
  E170: 'Embraer 170',
  E75L: 'Embraer 175',
  E190: 'Embraer 190',
  E195: 'Embraer 195',
  E290: 'Embraer E190-E2',
  E295: 'Embraer E195-E2',
  CRJ7: 'Bombardier CRJ700',
  CRJ9: 'Bombardier CRJ900',
  CRJX: 'Bombardier CRJ1000',
  AT45: 'ATR 42',
  AT46: 'ATR 42',
  AT72: 'ATR 72',
  AT75: 'ATR 72',
  AT76: 'ATR 72',
  DH8D: 'Dash 8 Q400',
  C172: 'Cessna 172',
  C152: 'Cessna 152',
  C182: 'Cessna 182',
  PC12: 'Pilatus PC-12',
  PC24: 'Pilatus PC-24',
  SR22: 'Cirrus SR22',
  DA40: 'Diamond DA40',
  DA42: 'Diamond DA42',
  P28A: 'Piper PA-28',
  C56X: 'Cessna Citation Excel',
  C68A: 'Cessna Citation Latitude',
  E55P: 'Embraer Phenom 300',
  GLEX: 'Bombardier Global Express',
  GLF6: 'Gulfstream G650',
  CL60: 'Bombardier Challenger 600',
  CL35: 'Bombardier Challenger 350',
  F2TH: 'Dassault Falcon 2000',
  EC35: 'Airbus Helicopters H135',
  EC45: 'Airbus Helicopters H145',
  H145: 'Airbus Helicopters H145',
  A400: 'Airbus A400M',
  EUFI: 'Eurofighter Typhoon',
  C17: 'Boeing C-17',
  C130: 'Lockheed C-130',
  C30J: 'Lockheed C-130J',
};
const CITY = {
  Munich: 'München',
  Cologne: 'Köln',
  Vienna: 'Wien',
  Zurich: 'Zürich',
  Rome: 'Rom',
  Milan: 'Mailand',
  Warsaw: 'Warschau',
  Prague: 'Prag',
  Copenhagen: 'Kopenhagen',
  Brussels: 'Brüssel',
  Lisbon: 'Lissabon',
  Athens: 'Athen',
  Nice: 'Nizza',
  Venice: 'Venedig',
  Geneva: 'Genf',
  Nuremberg: 'Nürnberg',
  Hanover: 'Hannover',
  Bucharest: 'Bukarest',
  Belgrade: 'Belgrad',
  Naples: 'Neapel',
  Gothenburg: 'Göteborg',
  Krakow: 'Krakau',
  Dusseldorf: 'Düsseldorf',
  'Palma De Mallorca': 'Palma de Mallorca',
};
function kindOf(a) {
  if (a.kind) return a.kind;
  const t = (a.type || '').toUpperCase(),
    c = a.cat || '';
  if (
    c === 'A7' ||
    /^(EC\d|H1[2-7]\d|R22|R44|R66|A109|A119|A139|A169|A189|B06|B407|B412|B429|B505|AS3|AS5|AS6|UH|S76|S92|NH90|TIGR|H47|H53|H60|H64|G2CA|EXPL|MI\d)/.test(
      t,
    )
  )
    return 'heli';
  if (
    a.mil ||
    /^(EUFI|TOR|F16|F35|F18|F15|A400|C17$|C130|C30J|C160|K35|KC\d|E3TF|E3CF|P8$|P3$|C27J|CN35|HAWK|T38)/.test(
      t,
    )
  )
    return 'mil';
  if (
    /^(FDX|UPS|GEC|BCS|CLX|ICV|BOX|ABR|TAY|NPT|SWN|DHK|DHX|MPH|CKS|GTI|ABW|SRR|LCO|KZR9)/.test(
      a.flight || '',
    ) ||
    /^(B77L|A3ST|BLCF)$/.test(t)
  )
    return 'cargo';
  if (/^(A30|A310|A33|A34|A35|A38|B74|B76|B77|B78|IL9|MD1)/.test(t)) return 'wide';
  if (/^(E1[3-9]|E2[79]|E7|CRJ|AT[47]|DH8|SF34|SB20|F70|F100|J328|D328|RJ|B46|JS|L410)/.test(t))
    return 'regio';
  if (
    /^(C25|C5[0-9]|C6[58]|C7[05]|E5[05]P|E35|E54|GL|GA|G[1-9]\d|CL[36]|F2TH|F9|FA\d|LJ|H25|PC24|BE40|PRM|HDJ|SF50|ASTR)/.test(
      t,
    )
  )
    return 'jet';
  if (/^(A31|A32|A19N|A2|B73|B3|BCS|B75|MD8|C919)/.test(t)) return 'narrow';
  return (
    { A1: 'light', A2: 'jet', A3: 'narrow', A4: 'narrow', A5: 'wide', A6: 'mil' }[c] ||
    (c[0] === 'B' ? 'light' : t ? 'light' : 'narrow')
  );
}
const air = {
  list: new Map(),
  routes: new Map(),
  fed: 0, // time of the report the list was filled from
  wait: 0, // no request before this moment
  fails: 0,
  mode: 'live',
  track: null,
  look: null,
};
// The one free service that lets web pages read its data. It allows 100 requests a day and network, so one is made every
// six minutes with a wide radius; in between every flight simply keeps its course. The last answer is kept in the browser,
// so that a reload costs nothing.
const FEED = {
  url: (a, o) => `https://avioadsb.org/v1/point/${a}/${o}/100`,
  every: 36e4,
  perDay: 95,
  key: 'kaskade-fluege',
  get() {
    try {
      return JSON.parse(localStorage.getItem(FEED.key)) || FEED.mem || {};
    } catch {
      return FEED.mem || {};
    }
  },
  set(o) {
    FEED.mem = o;
    try {
      localStorage.setItem(FEED.key, JSON.stringify(o));
    } catch {}
  },
};
// how long a flight may go on without news, in seconds: one that is coming in to land will not do so for minutes
const lasts = a => (a.alt < 7000 && (a.vs ?? 0) < -200 ? 100 : 600);
const fnote = t => ($('fnote').textContent = t),
  RAD = Math.PI / 180;
// Where a flight stands in the sky of the place, right now or some seconds back: km east and north, distance, bearing, elevation.
// Dead reckoning carries it on between reports; a correction from a new report is blended in, never jumped to.
function spot(a, back = 0) {
  const now = Date.now() - back * 1e3,
    h = (a.local ? (now - a.t) / 1e3 : Math.min(lasts(a), (now - a.t) / 1e3)) * a.gs * 0.000514444;
  let x, y;
  if (a.local) {
    x = a.local[0];
    y = a.local[1];
  } else {
    const c = Math.cos(place.lat * RAD) * 111.2;
    x = (a.lon - place.lon) * c;
    y = (a.lat - place.lat) * 111.2;
  }
  x += Math.sin(a.trk * RAD) * h;
  y += Math.cos(a.trk * RAD) * h;
  if (a.err) {
    const k = Math.exp(-(Date.now() - a.err[2]) / a.err[3]);
    x += a.err[0] * k;
    y += a.err[1] * k;
  }
  const km = Math.hypot(x, y),
    z = a.alt * 0.0003048;
  return {
    x,
    y,
    z,
    km,
    far: Math.hypot(km, z),
    brg: Math.atan2(x, y) / RAD,
    el: Math.atan2(z - (km * km) / 12742, Math.max(0.05, km)) / RAD,
  };
}
// fills the list from a report made at the moment `at`
function takeFlights(list, at) {
  const now = Date.now(),
    seen = new Set();
  air.fed = at;
  for (const p of list) {
    const alt = p.alt_baro === 'ground' ? 0 : +(p.alt_baro ?? p.alt_geom) || 0;
    if (p.lat == null || alt < 400 || !p.hex) continue;
    const old = air.list.get(p.hex),
      was = old && spot(old),
      a = {
        hex: p.hex,
        flight: (p.flight || '').trim(),
        reg: p.r || '',
        type: p.t || '',
        desc: p.desc || '',
        cat: p.category || '',
        mil: !!((p.dbFlags || 0) & 1),
        lat: p.lat,
        lon: p.lon,
        alt,
        gs: +p.gs || 0,
        vs: p.baro_rate ?? p.geom_rate ?? null,
        mach: +p.mach || 0,
        oat: p.oat ?? null,
        ws: p.ws ?? null,
        trk: +(p.track ?? p.true_heading) || 0,
        t: at - (p.seen_pos || 0) * 1e3,
      };
    seen.add(p.hex);
    if (was) {
      const n = spot(a),
        dx = was.x - n.x,
        dy = was.y - n.y,
        off = Math.hypot(dx, dy);
      // the further it has strayed from its guessed course, the more slowly it is led back
      if (off < 25) a.err = [dx, dy, now, Math.max(3500, off * 6000)];
    }
    air.list.set(p.hex, a);
  }
  for (const [h, a] of air.list) if (!a.local && !seen.has(h)) air.list.delete(h);
}
let polling = false;
async function poll() {
  if (polling || air.mode !== 'live' || !place || document.hidden) return;
  const now = Date.now(),
    lat = place.lat.toFixed(2),
    lon = place.lon.toFixed(2),
    at = lat + ',' + lon,
    day = new Date(now).toISOString().slice(0, 10),
    c = FEED.get(),
    used = c.day === day ? c.n : 0;
  for (const [h, a] of air.list) if (!a.local && now - a.t > lasts(a) * 1e3) air.list.delete(h);
  if (c.pos === at && now - c.at < FEED.every) {
    if (air.fed !== c.at) takeFlights(c.ac, c.at);
    return listFlights();
  }
  // at most one request in ten seconds, also when the place changes
  if (now < air.wait || now - (c.at || 0) < 11e3) return;
  if (used >= FEED.perDay) {
    air.fails = 1;
    air.list.forEach((a, h) => a.local || air.list.delete(h));
    listFlights();
    return fnote('Die Flugdaten sind für heute aufgebraucht. Du kannst Schiffe von Hand starten.');
  }
  polling = true;
  try {
    const j = await ask(FEED.url(lat, lon)),
      ac = (j.ac || j.aircraft || [])
        .filter(p => p.lat != null && p.alt_baro !== 'ground')
        .slice(0, 160)
        .map(
          ({
            hex,
            flight,
            r,
            t,
            desc,
            category,
            dbFlags,
            lat,
            lon,
            alt_baro,
            alt_geom,
            gs,
            baro_rate,
            geom_rate,
            mach,
            oat,
            ws,
            track,
            true_heading,
            seen_pos,
          }) => ({
            hex,
            flight,
            r,
            t,
            desc,
            category,
            dbFlags,
            lat,
            lon,
            alt_baro,
            alt_geom,
            gs,
            baro_rate,
            geom_rate,
            mach,
            oat,
            ws,
            track,
            true_heading,
            seen_pos,
          }),
        );
    air.fails = 0;
    const got = Date.now();
    FEED.set({ day, n: used + 1, pos: at, at: got, ac });
    // the place may have changed meanwhile
    if (place && at === place.lat.toFixed(2) + ',' + place.lon.toFixed(2)) takeFlights(ac, got);
  } catch {
    // ask again later, and less often each time
    air.wait = Date.now() + Math.min(36e5, 3e5 * 2 ** air.fails++);
    fnote('Flugdaten gerade nicht erreichbar. Du kannst Schiffe von Hand starten.');
  }
  polling = false;
  listFlights();
}
async function route(f) {
  if (!f || !/^[A-Z]{3}\d/.test(f)) return null;
  if (air.routes.has(f)) return air.routes.get(f);
  let r = null;
  try {
    const q = (await ask('https://api.adsbdb.com/v0/callsign/' + encodeURIComponent(f)))?.response
      ?.flightroute;
    if (q?.origin && q?.destination) {
      const n = p => CITY[p.municipality] || p.municipality || p.name;
      r = {
        from: n(q.origin),
        fc: q.origin.iata_code,
        to: n(q.destination),
        tc: q.destination.iata_code,
        line: q.airline?.name || '',
        no: q.callsign_iata || '',
        ...(q.origin.latitude != null && q.destination.latitude != null
          ? {
              a: [+q.origin.latitude, +q.origin.longitude],
              b: [+q.destination.latitude, +q.destination.longitude],
            }
          : {}),
      };
    }
  } catch (e) {
    if (!/404/.test(e.message)) return null;
  }
  air.routes.set(f, r);
  return r;
}
const modelOf = a =>
  MODEL[a.type] ||
  (a.desc
    ? a.desc.toLowerCase().replace(/(^|[\s-])[a-zäöü]/g, c => c.toUpperCase())
    : a.type || 'Typ unbekannt');
const near = () =>
  [...air.list.values()]
    .filter(a => a.local || place)
    .map(a => ({ a, s: spot(a) }))
    .filter(q => q.a.local || q.s.km < 75)
    .sort((p, q) => p.s.far - q.s.far);
const ROSE = ['Norden', 'Nordosten', 'Osten', 'Südosten', 'Süden', 'Südwesten', 'Westen', 'Nordwesten'],
  where = s =>
    'im ' + ROSE[(Math.round(s.brg / 45) + 8) % 8] + ', ' + Math.round(Math.max(0, s.el)) + '° hoch';
function listFlights() {
  const box = $('fl');
  box.textContent = '';
  if (air.mode === 'off') return fnote('');
  const n = near(),
    real = n.filter(q => !q.a.local).length;
  if (air.mode === 'manual') fnote('');
  else if (!air.fails)
    fnote(
      place
        ? real
          ? real + (real === 1 ? ' Flug' : ' Flüge') + ' in der Nähe, anklicken zum Ansehen'
          : 'Gerade kein Flug in der Nähe'
        : 'Dafür fehlt noch ein Ort.',
    );
  for (const { a, s } of n.slice(0, 7)) {
    const b = document.createElement('button'),
      x = document.createElement('b'),
      y = document.createElement('span'),
      z = document.createElement('small');
    b.type = 'button';
    if (air.track === a.hex) b.className = 'on';
    x.textContent = a.local ? SHIP[a.kind] : a.flight || a.reg || a.hex.toUpperCase();
    const t = r => (y.textContent = a.local ? 'Von Hand gestartet' : r ? r.from + ' → ' + r.to : modelOf(a));
    t(air.routes.get(a.flight));
    z.textContent = where(s);
    b.append(x, y, z);
    b.onclick = () => {
      air.track = air.track === a.hex ? null : a.hex;
      listFlights();
    };
    box.append(b);
    if (!a.local && a.flight && !air.routes.has(a.flight)) route(a.flight).then(r => r && t(r));
  }
}
const PAINT = [
  [0.62, 0.1, 0.05],
  [0.05, 0.22, 0.42],
  [0.66, 0.34, 0.04],
  [0.05, 0.34, 0.3],
  [0.42, 0.42, 0.4],
  [0.35, 0.06, 0.12],
  [0.12, 0.14, 0.4],
  [0.58, 0.5, 0.1],
];
function tone(s) {
  let h = 0;
  for (const c of s.slice(0, 3)) h = (h * 31 + c.charCodeAt(0)) % 997;
  return PAINT[h % 8];
}
const de = n => Math.round(n).toLocaleString('de-DE');
function facts(a) {
  const s = spot(a),
    r = air.routes.get(a.flight),
    k = kindOf(a),
    last = de(a.alt * 0.3048) + ' m hoch, ' + de(a.gs * 1.852) + ' km/h, ' + de(s.far) + ' km entfernt';
  if (a.local) return [SHIP[k], 'Von Hand gestartet', 'Kein echter Flug', last];
  return [
    r?.no || a.flight || a.reg || a.hex.toUpperCase(),
    r ? r.from + ' → ' + r.to : 'Ziel nicht bekannt',
    (r?.line ? r.line + ', ' : '') + modelOf(a) + ' · ' + SHIP[k],
    last,
  ];
}
// A ship started by hand is an airliner too: real cruising height and speed, on a course that crosses the present line of sight.
const CRUISE = {
  wide: [36000, 485],
  cargo: [34000, 470],
  narrow: [33000, 450],
  regio: [21000, 300],
  jet: [39000, 460],
  light: [3500, 110],
  heli: [1800, 125],
  mil: [26000, 520],
};
let handNo = 0;
function byHand() {
  let k = $('kind').value;
  if (k === 'any') k = Object.keys(SHIP)[handNo % 8];
  handNo++;
  const [alt, gs] = CRUISE[k],
    el = Math.max(28, Math.min(70, S.cam.pitch / RAD + 8)),
    b = (S.cam.yaw / RAD - SOUTH + 180) * RAD,
    d = (alt * 0.0003048) / Math.tan(el * RAD),
    side = handNo % 2 ? 1 : -1,
    trk = b / RAD + 90 * side,
    run = gs * 0.000514444 * 22;
  const a = {
    hex: 'hand' + handNo,
    local: [Math.sin(b) * d - Math.sin(trk * RAD) * run, Math.cos(b) * d - Math.cos(trk * RAD) * run],
    kind: k,
    paint: handNo % 8,
    flight: '',
    reg: '',
    type: '',
    desc: '',
    cat: '',
    alt,
    gs,
    trk: (trk + 720) % 360,
    t: Date.now(),
  };
  air.list.set(a.hex, a);
  listFlights();
  return a;
}
$('air').onchange = () => {
  air.mode = $('air').value;
  for (const [h, a] of air.list) if (!a.local || air.mode === 'off') air.list.delete(h);
  air.track = null;
  listFlights();
  poll();
};
$('call').onclick = () => {
  if (air.mode === 'off') {
    $('air').value = air.mode = 'manual';
    saveSettings();
  }
  byHand();
};
{
  air.mode = $('air').value;
  listFlights();
  setInterval(poll, 15000);
}
$('geo').onclick = () => locate(false);
$('place').onsubmit = async e => {
  e.preventDefault();
  const q = $('city').value.trim();
  if (!q) return;
  note('Ort wird gesucht');
  try {
    const r = await find(q);
    if (!r) return note('Diesen Ort habe ich nicht gefunden.');
    const p = { lat: r.latitude, lon: r.longitude, name: r.name, tz: r.timezone };
    LS.set({ place: p });
    $('city').value = '';
    editPlace(false);
    $('wx').value = 'live';
    saveSettings();
    setPlace(p);
  } catch {
    note('Die Ortssuche ist gerade nicht erreichbar.');
  }
};
$('wx').onchange = clock;
for (const i of ['tod', 'doy'])
  $(i).addEventListener('input', () => {
    $('live').checked = false;
    clock();
  });
$('live').onchange = clock;
{
  const o = LS.get();
  if (o.place) setPlace(o.place);
  else locate(true);
}
clock();
setInterval(clock, 1000);
setInterval(() => (document.hidden && !$('snd').checked) || weather(), 6e5);
let seen = Date.now();
document.addEventListener('visibilitychange', () => {
  if (document.hidden) seen = Date.now();
  else {
    clock();
    if (Date.now() - seen > 3e5) weather();
  }
});
// controls show while the mouse moves and fade right after; the clock stays
{
  let t,
    x = -1,
    y = -1,
    held = false;
  const B = document.body.classList,
    ui = e => e.target.closest?.('.ui'),
    busy = () =>
      held ||
      // an open panel stays, and with it everything else
      panelOpen() ||
      !$('views').hidden ||
      (/^(text|select-one)$/.test(document.activeElement?.type || '') &&
        !!document.activeElement.closest('.ui'));
  const rest = ms => {
      clearTimeout(t);
      t = setTimeout(() => (busy() ? rest(1200) : B.add('idle')), ms);
    },
    wake = (ms = 2200) => {
      B.remove('idle');
      rest(ms);
    };
  addEventListener(
    'pointermove',
    e => {
      if (x < 0 || Math.abs(e.clientX - x) + Math.abs(e.clientY - y) > 1) {
        const first = x < 0;
        x = e.clientX;
        y = e.clientY;
        if (!first) wake();
      }
    },
    { passive: true },
  );
  addEventListener(
    'pointerdown',
    e => {
      held = !!ui(e);
      if (e.pointerType !== 'mouse') wake(4000);
    },
    { passive: true },
  );
  for (const n of ['pointerup', 'pointercancel'])
    addEventListener(
      n,
      () => {
        held = false;
      },
      { passive: true },
    );
  addEventListener('input', e => {
    if (ui(e)) wake();
  });
  addEventListener('change', e => {
    if (ui(e)) {
      if (e.target.tagName === 'SELECT') e.target.blur();
      wake();
    }
  });
  // keyboard users reach them with Tab
  addEventListener('keyup', e => {
    if (e.key === 'Tab' && document.activeElement.closest('.ui')) wake(5000);
  });
  B.add('idle');
}
