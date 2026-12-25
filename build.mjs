// Builds the site without any dependency.
//
//   node build.mjs           dist/ (for GitHub Pages) and dist/Szenen.html (everything in one file)
//   node build.mjs --serve   the same, then serves dist/ on http://localhost:8080 and rebuilds on every change
//
// The files under src/ are not ES modules. They are parts of one script and are joined in the order
// below, so they share one scope: a new file has to be added to a list here.
import { createHash } from 'node:crypto';
import {
  cpSync,
  existsSync,
  mkdirSync,
  readFileSync,
  readdirSync,
  rmSync,
  watch,
  writeFileSync,
} from 'node:fs';
import { createServer } from 'node:http';
import { dirname, extname, join, normalize, resolve, sep } from 'node:path';
import { fileURLToPath } from 'node:url';
import { Script } from 'node:vm';

const ROOT = dirname(fileURLToPath(import.meta.url));
const DIST = join(ROOT, 'dist');

// Order in the scene menu; the first one is the default.
const SCENES = ['schacht', 'kueste', 'outpost'];

// Lives as long as the page.
const APP = [
  'setup',
  'icons',
  'clock-weather',
  'wind',
  'settings',
  'flights',
  'tide',
  'quality',
  'panel',
  'menu',
  'positions',
];

// Body of main(): runs again for every scene, on a fresh canvas.
const ENGINE = [
  'start',
  'volumes',
  'programs',
  'geometry',
  'meshes',
  'solids',
  'lamps',
  'ships',
  'sky-traffic',
  'gaze',
  'field-glass',
  'flight-label',
  'ground',
  'rover',
  'figure',
  'people',
  'dish',
  'land',
  'displays',
  'panes',
  'night-light',
  'targets',
  'sun-shadow',
  'precip',
  'draw',
  'picking',
  'input',
  'sound',
  'room-sound',
  'loop',
];

const read = path => readFileSync(join(ROOT, path), 'utf8');

// glsl('shaders/x.glsl') becomes a template literal with the content of that file,
// so ${SCENE...} inside a shader is filled in when shaders() runs.
function part(path) {
  const code = read(`src/${path}.js`).replace(/\bglsl\(\s*'([^']+)'\s*\)/g, (_, file) => {
    const text = read(`src/${file}`).trimEnd();
    if (text.includes('`')) throw new Error(`src/${file}: backticks are not allowed in shader files`);
    return '`' + text + '`';
  });
  return `// ===== src/${path}.js =====\n${code}`;
}

function script() {
  return [
    part('scenes/helpers'),
    ...SCENES.map(id => part(`scenes/${id}`)),
    part('shaders'),
    '{',
    ...APP.map(name => part(`app/${name}`)),
    'async function main() {',
    ...ENGINE.map(name => part(`engine/${name}`)),
    '}',
    'main().catch(e => {',
    '  console.error(e);',
    "  fail('Die 3D-Ansicht konnte nicht starten. Du siehst das Standbild.');",
    '});',
    '}',
    '',
  ].join('\n');
}

const TYPES = {
  '.html': 'text/html; charset=utf-8',
  '.js': 'text/javascript; charset=utf-8',
  '.css': 'text/css; charset=utf-8',
  '.json': 'application/json',
  '.png': 'image/png',
  '.jpg': 'image/jpeg',
};

function swapOnce(text, from, to) {
  if (text.split(from).length !== 2) throw new Error(`src/index.html: expected exactly one ${from}`);
  return text.replace(from, () => to);
}

function build() {
  // every build gets its own mark behind the file names: browsers never mix old and new files
  const mark = createHash('sha256');
  for (const dir of ['src', 'scenes', 'assets'])
    for (const name of readdirSync(join(ROOT, dir), { recursive: true }).sort())
      if (extname(name)) mark.update(name).update(readFileSync(join(ROOT, dir, name)));
  const stamp = `?v=${mark.digest('hex').slice(0, 10)}`;
  const js = script().replace("const STAMP = '';", `const STAMP = '${stamp}';`);
  new Script(js, { filename: 'app.js' }); // syntax check
  const css = read('src/style.css');
  const html = read('src/index.html');

  rmSync(DIST, { recursive: true, force: true });
  mkdirSync(DIST, { recursive: true });
  writeFileSync(
    join(DIST, 'index.html'),
    swapOnce(
      swapOnce(html, 'href="style.css"', `href="style.css${stamp}"`),
      'src="app.js"',
      `src="app.js${stamp}"`,
    ),
  );
  writeFileSync(join(DIST, 'style.css'), css.replace(/(url\((?:scenes|assets)\/[^)]+)\)/g, `$1${stamp})`));
  writeFileSync(join(DIST, 'app.js'), js);
  writeFileSync(join(DIST, '.nojekyll'), '');
  cpSync(join(ROOT, 'assets'), join(DIST, 'assets'), { recursive: true });
  for (const id of SCENES) cpSync(join(ROOT, 'scenes', id), join(DIST, 'scenes', id), { recursive: true });

  // the single file: styles, code, pictures and scene data inside one page
  const base64 = path => readFileSync(join(ROOT, path)).toString('base64');
  const inlineCss = css.replace(
    /url\(['"]?((?:scenes|assets)\/[^'")]+)['"]?\)/g,
    (_, path) => `url(data:${TYPES[extname(path)]};base64,${base64(path)})`,
  );
  const data = [
    ...SCENES.flatMap(id => [`scenes/${id}/light.png`, `scenes/${id}/scene.json`]),
    'assets/panels.png',
  ]
    .map(path => `<script type="text/plain" id="${path}">${base64(path)}</script>`)
    .join('\n');
  let page = swapOnce(html, '<link rel="stylesheet" href="style.css" />', `<style>\n${inlineCss}</style>`);
  page = swapOnce(page, '<script src="app.js"></script>', `${data}\n<script>\n${js}</script>`);
  writeFileSync(join(DIST, 'Szenen.html'), page);
}

function files(dir, prefix = '') {
  return readdirSync(dir, { withFileTypes: true }).flatMap(entry =>
    entry.isDirectory()
      ? files(join(dir, entry.name), `${prefix}${entry.name}/`)
      : [[prefix + entry.name, readFileSync(join(dir, entry.name)).length]],
  );
}

function report() {
  for (const [name, size] of files(DIST))
    console.log(`${(size / 1024).toFixed(0).padStart(7)} KB  dist/${name}`);
}

function serve(port) {
  createServer((request, response) => {
    const path = decodeURIComponent(new URL(request.url, 'http://localhost').pathname);
    const file = resolve(DIST, '.' + normalize(path.endsWith('/') ? path + 'index.html' : path));
    if (!file.startsWith(DIST + sep) || !existsSync(file)) return response.writeHead(404).end('Not found');
    try {
      const body = readFileSync(file);
      response
        .writeHead(200, {
          'content-type': TYPES[extname(file)] ?? 'application/octet-stream',
          'cache-control': 'no-store',
        })
        .end(body);
    } catch {
      response.writeHead(404).end('Not found');
    }
  }).listen(port, '127.0.0.1', () => console.log(`\nhttp://localhost:${port}`));

  let timer;
  const again = () => {
    clearTimeout(timer);
    timer = setTimeout(() => {
      try {
        build();
        console.log(`${new Date().toLocaleTimeString()}  rebuilt`);
      } catch (error) {
        console.error(error.message);
      }
    }, 150);
  };
  for (const dir of ['src', 'scenes', 'assets']) watch(join(ROOT, dir), { recursive: true }, again);
}

build();
report();
if (process.argv.includes('--serve')) serve(Number(process.env.PORT) || 8080);
