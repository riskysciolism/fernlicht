// Opens the built page in Chromium with faked weather and flight services and looks for errors.
//
//   npm install && npx playwright install chromium     once
//   npm test                                           all scenes, scene change, single file
//   npm test -- kueste 2026-12-24T16:30Z 0 Diensttür   one picture: scene, time, weather code, view
//
// Pictures land in tests/out/. CHROME=/path/to/chrome uses an installed browser.
// '#test' in the address stops the draw loop and puts the inner workings on window.T.
import { spawn } from 'node:child_process';
import { mkdirSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { chromium } from 'playwright';

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..');
const OUT = join(ROOT, 'tests', 'out');
const PORT = process.env.PORT ?? '8099';
const SITE = `http://localhost:${PORT}/`;
mkdirSync(OUT, { recursive: true });

const server = spawn(process.execPath, [join(ROOT, 'build.mjs'), '--serve'], {
  env: { ...process.env, PORT },
  stdio: ['ignore', 'pipe', 'inherit'],
});
await new Promise((resolve, reject) => {
  server.stdout.on('data', text => String(text).includes('http://localhost') && resolve());
  server.on('exit', code => reject(new Error(`build.mjs ended with ${code}`)));
});

const errors = [];
const browser = await chromium.launch({
  executablePath: process.env.CHROME || undefined,
  args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist'],
});

const WEATHER = {
  timezone: 'Europe/Berlin',
  current: {
    temperature_2m: 3.4,
    weather_code: 2,
    cloud_cover: 40,
    wind_speed_10m: 6,
    wind_direction_10m: 270,
    wind_gusts_10m: 11,
  },
};
const PLACE = { results: [{ name: 'Berlin', latitude: 52.52, longitude: 13.41, timezone: 'Europe/Berlin' }] };
const FLIGHTS = {
  ac: [
    { hex: '3c6444', flight: 'DLH1802 ', r: 'D-AINA', t: 'A20N', category: 'A3', lat: 52.63, lon: 13.55 },
    { hex: '896180', flight: 'UAE51   ', r: 'A6-EUA', t: 'A388', category: 'A5', lat: 52.4, lon: 13.1 },
  ].map(plane => ({ ...plane, alt_baro: 31000, gs: 430, track: 120, baro_rate: 0, seen_pos: 1 })),
};

const PHONE = {
  viewport: { width: 412, height: 780 },
  deviceScaleFactor: 2.6,
  isMobile: true,
  hasTouch: true,
};

async function open(url, device = { viewport: { width: 1100, height: 620 } }) {
  const context = await browser.newContext({
    ...device,
    timezoneId: 'Europe/Berlin',
    geolocation: { latitude: 52.52, longitude: 13.41 },
    permissions: url.startsWith('http') ? ['geolocation'] : [],
  });
  const page = await context.newPage();
  page.on('pageerror', error => errors.push(`${url}: ${error}`));
  page.on('console', message => {
    if (message.type() === 'error' && !/ERR_FAILED|status of 404/.test(message.text()))
      errors.push(`${url}: ${message.text().slice(0, 600)}`);
  });
  await page.route(
    address => !['localhost', ''].includes(address.hostname),
    route => {
      const { hostname } = new URL(route.request().url());
      const answer = hostname.startsWith('geocoding')
        ? PLACE
        : hostname.endsWith('open-meteo.com')
          ? WEATHER
          : hostname === 'avioadsb.org'
            ? FLIGHTS
            : null;
      if (!answer) return route.abort();
      return route.fulfill({
        headers: { 'access-control-allow-origin': '*' },
        contentType: 'application/json',
        body: JSON.stringify(answer),
      });
    },
  );
  await page.goto(url);
  await page.waitForSelector('canvas.go', { timeout: 120_000 });
  return page;
}

async function picture(page, name, { time, weather, view }) {
  const data = await page.evaluate(
    ({ time, weather, view }) => {
      const { T } = window;
      T.setNow(() => Date.parse(time));
      document.getElementById('wx').value = weather;
      T.S.cam = { ...(T.VIEWS[view] ?? Object.values(T.VIEWS)[0]) };
      for (let i = 0; i < 220; i++) T.step(0.05, i * 50);
      T.S.cam = { ...(T.VIEWS[view] ?? Object.values(T.VIEWS)[0]) };
      for (let i = 0; i < 8; i++) T.draw([0, 0]);
      return document.querySelector('canvas').toDataURL('image/jpeg', 0.92);
    },
    { time, weather, view },
  );
  writeFileSync(join(OUT, `${name}.jpg`), Buffer.from(data.split(',')[1], 'base64'));
  console.log(`tests/out/${name}.jpg`);
}

try {
  const [scene, time, weather = '0', view] = process.argv.slice(2);
  if (scene) {
    const page = await open(`${SITE}#test&szene=${scene}`);
    await picture(page, scene, { time: time ?? new Date().toISOString(), weather, view });
  } else {
    for (const id of ['schacht', 'kueste', 'outpost']) {
      const page = await open(`${SITE}#test&szene=${id}`);
      await picture(page, `${id}-tag`, { time: '2026-12-24T11:00Z', weather: '0' });
      await picture(page, `${id}-nacht`, { time: '2026-12-24T21:00Z', weather: '63' });
      await page.context().close();
    }

    // phones get the light version by themselves
    for (const id of ['schacht', 'kueste', 'outpost']) {
      const phone = await open(`${SITE}#test&szene=${id}`, PHONE);
      if (!(await phone.evaluate(() => window.T.LITE))) errors.push(`${id}: no light version on a phone`);
      await picture(phone, `${id}-handy`, { time: '2026-12-24T11:00Z', weather: '0' });
      await phone.context().close();
    }

    // positions and settings survive a reload, the reset brings the defaults back
    const menu = await open(`${SITE}#test&szene=kueste`);
    const press = selector =>
      menu
        .locator(selector)
        .first()
        .evaluate(element => element.click());
    const state = () =>
      menu.evaluate(() => ({
        rows: [...document.querySelectorAll('#vlist > ul .go')].map(row => row.textContent),
        flow: document.getElementById('flow').value,
      }));
    const expect = (what, right) => right || errors.push(`menu: ${what}`);
    await press('#bviews');
    const before = await state();
    await menu.locator('#vname2').evaluate(input => (input.value = 'Test'));
    await press('#vsave button');
    await press('#vlist .icon[data-icon="hide"]');
    await menu.locator('#flow').evaluate(input => {
      input.value = 11;
      input.dispatchEvent(new Event('input', { bubbles: true }));
    });
    await menu.reload();
    await menu.waitForSelector('canvas.go', { timeout: 120_000 });
    await press('#bviews');
    const after = await state();
    expect('own position kept', after.rows[0] === 'Test' && after.flow === '11');
    expect('given position hidden', !after.rows.includes(before.rows[0]));
    // a set time of day moves the sun, not the clock; controls without effect are hidden
    const clock = () => menu.evaluate(() => document.getElementById('ct').textContent);
    const real = await clock();
    await menu.locator('#tod').evaluate(input => {
      input.value = 185;
      input.dispatchEvent(new Event('input', { bubbles: true }));
      window.T.step(0.05, 0);
      window.T.clock();
    });
    const shown = await menu.evaluate(() => document.getElementById('todv').textContent);
    const later = await clock();
    expect('time of day', shown === '3:05' && later !== '03:05' && later.slice(0, 2) === real.slice(0, 2));
    // wind from the west blows towards where the sun rises; by hand it follows the sliders
    const blown = await menu.evaluate(() => {
      const { T } = window,
        run = () => {
          for (let i = 0; i < 400; i++) T.step(0.05, i * 50);
          return (Math.atan2(T.env.wx, T.env.wz) * 180) / Math.PI;
        },
        off = (a, b) => Math.abs(((a - b + 540) % 360) - 180);
      const real = off(run(), T.SC.south - 90),
        text = document.getElementById('windT').textContent;
      document.getElementById('wlive').checked = false;
      document.getElementById('wdir').value = 180;
      document.getElementById('wspd').value = 72;
      return { real, text, set: off(run(), T.SC.south + 180), v: Math.hypot(T.env.wx, T.env.wz) };
    });
    expect(
      `wind ${JSON.stringify(blown)}`,
      blown.real < 2 &&
        blown.set < 2 &&
        Math.abs(blown.v - 20) < 0.5 &&
        blown.text === '22 km/h aus Westen, Böen 40',
    );
    expect('hidden volume', await menu.evaluate(() => document.getElementById('vol').parentElement.hidden));
    await press('#reset');
    await press('#resetOwn');
    await press('#resetYes');
    expect('reset', JSON.stringify(await state()) === JSON.stringify(before));
    await menu.context().close();

    // flights: one request, none after a reload, and a failure is not repeated at once
    const sky = await browser.newContext({ timezoneId: 'Europe/Berlin' });
    const flights = await sky.newPage();
    let asked = 0,
      up = true;
    flights.on('pageerror', error => errors.push(`flights: ${error.message}`));
    await sky.route(
      address => !['localhost', ''].includes(address.hostname),
      route => {
        const { hostname } = new URL(route.request().url());
        const answer = hostname.startsWith('geocoding')
          ? PLACE
          : hostname.endsWith('open-meteo.com')
            ? WEATHER
            : hostname === 'avioadsb.org' && ++asked && up
              ? FLIGHTS
              : null;
        return answer
          ? route.fulfill({
              headers: { 'access-control-allow-origin': '*' },
              contentType: 'application/json',
              body: JSON.stringify(answer),
            })
          : route.abort();
      },
    );
    const count = () => flights.evaluate(() => [...window.T.air.list.values()].filter(a => !a.local).length);
    await flights.goto(`${SITE}#test&szene=schacht`);
    await flights.waitForSelector('canvas.go', { timeout: 120_000 });
    await flights.waitForFunction(() => window.T.air.list.size > 1, null, { timeout: 30_000 });
    expect('flights asked once', asked === 1 && (await count()) === 2);
    await flights.reload();
    await flights.waitForSelector('canvas.go', { timeout: 120_000 });
    await flights.waitForFunction(() => window.T.air.list.size > 1, null, { timeout: 30_000 });
    expect('flights from the store', asked === 1);
    up = false;
    await flights.evaluate(async () => {
      const kept = JSON.parse(localStorage.getItem('kaskade-fluege'));
      localStorage.setItem('kaskade-fluege', JSON.stringify({ ...kept, at: kept.at - 4e5 }));
      for (let i = 0; i < 4; i++) {
        document.getElementById('air').onchange();
        await new Promise(done => setTimeout(done, 400));
      }
    });
    expect(`failed request not repeated (${asked})`, asked === 2);
    await sky.close();

    // the outpost: nobody leaves through a pane, rain wets the side it comes from, the telescope finds its source
    const post = await open(`${SITE}#test&szene=outpost`);
    const room = await post.evaluate(() => {
      const { T } = window,
        set = (id, value) => (document.getElementById(id).value = value);
      let out = 0;
      for (let i = 0; i < 24; i++) {
        T.S.cam = { x: 0, y: 1.6, z: i % 2 ? -4 : -0.5, yaw: i * 0.52, pitch: 0 };
        T.SCENE.was = null;
        T.setB();
        for (const key of ['keydown', 'keyup']) {
          dispatchEvent(new KeyboardEvent(key, { key: 'w' }));
          for (let k = 0; k < 160; k++) T.step(0.05, k * 50);
        }
        if (!T.SCENE.inside(T.S.cam)) out++;
      }
      T.S.cam = { ...Object.values(T.VIEWS)[0] };
      document.getElementById('wlive').checked = false;
      set('wspd', 40);
      set('wx', '63');
      const wet = [90, 270].map(from => {
        set('wdir', from);
        for (let i = 0; i < 2500; i++) T.step(0.05, i * 50);
        return T.panes.list.map(p => p.wet);
      });
      const s = T.scope,
        far = s.off;
      set('wx', '0');
      for (let i = 0; i < 6000; i++) T.step(0.05, i * 50);
      return {
        out,
        lee: Math.max(...wet[0].map((v, i) => Math.abs(v - wet[1][i]))),
        far,
        k: s.k,
        el: s.el,
        dry: Math.max(...T.panes.list.map(p => p.wet)),
      };
    });
    expect(
      `outpost ${JSON.stringify(room)}`,
      room.out === 0 && room.lee > 0.15 && room.dry < 0.02 && room.k >= 0 && room.far < 0.5 && room.el > 15,
    );
    await post.context().close();

    // the errand vehicle leaves tracks that survive a reload and can be wiped
    const ride = await open(`${SITE}#test&szene=kueste`);
    const prints = () => ride.evaluate(() => window.T.rides.list.length);
    await ride.evaluate(() => {
      const { T } = window;
      let step;
      for (let i = 0; i < 20 && !step?.value; i++) {
        const search = T.findWay();
        do step = search.next();
        while (!step.done);
      }
      T.sendRover(step.value);
      T.crewDepart();
      for (let t = 0; T.rover.line && t < 900; t += 0.05) T.step(0.05, t * 1000);
    });
    expect('ride kept', (await prints()) === 1);
    await ride.reload();
    await ride.waitForSelector('canvas.go', { timeout: 120_000 });
    expect('ride after reload', (await prints()) === 1);
    await ride.locator('#unprint').evaluate(button => button.click());
    expect('tracks wiped', (await prints()) === 0);
    // people: errands run to their end, nobody leaves the world, the vehicle never moves without its driver
    const life = await ride.evaluate(() => {
      const { T } = window,
        { folk, rover } = T.crew,
        seen = { busy: 0, most: 0, ghost: 0, lost: 0, walks: 0 };
      for (let i = 0; i < 24000; i++) {
        T.step(0.05, i * 50);
        if (T.rover.line && Math.abs(T.rover.v) > 0.05 && !rover.seats[0]) seen.ghost++;
        if (i % 20) continue;
        const out = T.outside();
        seen.most = Math.max(seen.most, out);
        if (out) seen.busy++;
        if (folk.some(p => !Number.isFinite(p.x + p.y + p.hipY) || (p.shown && p.y < -1))) seen.lost++;
      }
      return { ...seen, walks: T.rides.feet.length };
    });
    expect(
      `people ${JSON.stringify(life)}`,
      life.busy > 0 && life.most < 6 && !life.ghost && !life.lost && life.walks > 0,
    );
    await ride.context().close();

    // changing the scene while the page runs
    const live = await open(`${SITE}#szene=schacht`);
    await live.locator('#menu button', { hasText: 'Küste' }).evaluate(button => button.click());
    await live.waitForFunction(
      () => document.title === 'Türme an der Küste' && document.querySelector('canvas.go'),
      null,
      { timeout: 120_000 },
    );
    await live.waitForTimeout(3000);

    // changing the quality rebuilds the scene and leaves the viewer in place
    await live.evaluate(() => {
      const quality = document.getElementById('qual');
      quality.value = 'mobile';
      quality.dispatchEvent(new Event('change'));
    });
    await live.waitForFunction(() => document.body.classList.contains('swap'));
    await live.waitForFunction(
      () => !document.body.classList.contains('swap') && document.querySelector('canvas.go'),
      null,
      { timeout: 120_000 },
    );
    await live.waitForTimeout(2000);
    await live.context().close();

    // the single file, opened from disk
    const single = await open(`${pathToFileURL(join(ROOT, 'dist', 'Szenen.html'))}#test&szene=kueste`);
    await picture(single, 'einzeldatei', { time: '2026-12-24T15:10Z', weather: '3' });
  }
} catch (error) {
  errors.push(String(error));
} finally {
  await browser.close();
  server.kill();
}

if (errors.length) {
  console.error(`\n${errors.length} error(s)\n` + errors.join('\n'));
  process.exit(1);
}
console.log('no errors');
process.exit(0);
