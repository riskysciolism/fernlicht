SCENES.outpost = {
  id: 'outpost',
  name: 'Mountain Outpost',
  wip: 'In Arbeit', // badge in the scene picker; take it out when the scene is done
  line: 'Eine Station über den Klippen und ihr Radioteleskop',
  near: 0.07,
  upright: true,
  room: true,
  ui: {
    depth: 'Höhe',
    walk: 'Rundgang durch die Station',
    aria: '3D-Ansicht der Bergstation. Ziehen zum Umsehen, W A S D zum Gehen, Q und E für ab und auf.',
  },
  sky: { k: 0.24, open: 11.5, above: -9999, sun: 0.27, fog: 0.15, reach: 5200, clr: 0.1, rim: 7, rain: 400, veil: 0.3 },
  clouds: { y: [-290, 8], size: 420, density: 0.045, th: 0.69, wind: 0.9, calm: 3.4, reach: 3000, banks: true },
  lampK: 1.7,
  eyes: 1.18, // how far they open indoors: little, so that the view outside keeps its colours
  sway: 0.12,
  pace: c => (SCENE.inside(c) ? 0.1 : 0.7),
  damp: 0.12,
  crust: 0,
  rust: 0.2,
  tint: [0.5, 1.06, 1.3],
  south: 38,
  far: 7200,
  height: [0.7, 60],
  volume: { min: [-4.4, -1.2, -8.7], size: [9, 5.04, 12.32], cells: [64, 36, 88], columns: 13, open: true },
  shadow: { min: [-3.4, -0.6, -8], max: [3.8, 3, 2.6], reach: 40 },
  air: [180, 520],
  glow: null,
  views: {
    Pult: { x: 0, y: 1.75, z: 0, yaw: 0, pitch: -0.351 },
    Schüssel: { x: -1.0, y: 1.5, z: -1.5, yaw: -0.93, pitch: 0.02 },
    Wohnraum: { ...look(-1.15, 1.62, -0.35, 0.62, 1.2, -6.4) },
    Arbeitsplatz: { ...look(-0.2, 1.45, -4.7, -0.5, 1.28, -7.2) },
    Schaltwand: { ...look(-0.2, 1.5, -3.6, -2.7, 1.2, -5.5) },
    Sofa: { ...look(2.2, 1.12, -4.9, -1.7, 1.2, -0.4) },
    'Am Fenster': { ...look(2.0, 1.55, -3.0, 9, 0.6, -6.5) },
    Bunker: { ...look(1.0, 1.7, 1.15, 47, -24, 86) },
    'Von draußen': { ...look(24, 9, 27, -1, 0.5, -2), cut: 1 },
    Teleskop: { ...look(-64, 6, 18, -117, 10, 56), cut: 1 },
  },
  walk: [
    [0, 1.65, 0.1],
    [-0.3, 1.65, -0.7],
    [-1.3, 1.65, -1.5],
    [-1.6, 1.65, -2.8],
    [-1.0, 1.65, -4.4],
    [0.2, 1.65, -5.0],
    [1.2, 1.65, -5.2],
    [1.7, 1.65, -4.6],
    [1.6, 1.65, -3.0],
    [1.3, 1.65, -1.6],
    [0.5, 1.65, -0.7],
    [0.2, 1.65, 0.0],
  ],
  inside: c =>
    c.y > -0.1 &&
    c.y < 2.8 &&
    c.x > -2.95 &&
    ((c.z <= 0.1 && c.z > -7.5 && c.x < 3.4 && (c.x - 1.95) * 1.57 + (c.y - 2.62) < 0.1) ||
      (c.z > 0 && c.x < 2 && c.x * 0.1635 + c.y * 0.1564 + c.z * 0.9741 < 1.97 && c.x * -0.5123 + c.y * 0.6746 + c.z * 0.5315 < 2.566)),
  // indoors nobody walks through walls or panes; outside one floats above the rock
  bounds(c, floor) {
    if (SCENE.inside(SCENE.was ?? c)) {
      c.y = Math.max(0.7, Math.min(2.3, c.y));
      c.x = Math.max(-2.65, Math.min(c.z > -0.15 ? 1.6 : Math.min(3.0, 1.95 + (2.62 - c.y) / 1.57 - 0.14), c.x));
      c.z = Math.max(-6.9, c.z);
      for (const [x, y, z, d] of [
        [0.1635, 0.1564, 0.9741, 1.72],
        [-0.5123, 0.6746, 0.5315, 2.34],
      ]) {
        const e = c.x * x + c.y * y + c.z * z - d;
        if (e > 0 && c.z > -0.7) {
          c.x -= e * x;
          c.z -= e * z;
        }
      }
    } else {
      const r = Math.hypot(c.x, c.z);
      if (r > 420) {
        c.x *= 420 / r;
        c.z *= 420 / r;
      }
      c.y = Math.max(floor(c.x, c.z) + 1.5, Math.min(160, c.y));
    }
    SCENE.was = { x: c.x, y: c.y, z: c.z };
  },
  water: () => 900,
  gale: true, // the wind takes the place of the water in the sound
  hearth: [2.02, 0.3, -6.8],
  // the country round the cabin; everything is worked out when the scene starts, see engine/land.js
  land: {
    // mesas: outline (x, z), height of the top, depth of the walls, how fast they widen, roughness, grass
    mesas: [
      {
        out: [[-10, -4], [-4, -1.6], [3, -2.2], [7, 1.5], [13, 3.4], [20, 1], [31, -10], [46, -34], [44, -78], [6, -112], [-42, -92], [-46, -46], [-26, -16]],
        top: -1.8, deep: 330, wide: 0.16, rough: 0.7, step: 0.8, rise: [0.16, 26], n: 360, rows: 70, roll: 4,
      },
      {
        out: [[-56, 130], [-50, 158], [-38, 176], [-29, 196], [-33, 228], [-8, 258], [2, 286], [16, 310], [23, 336], [8, 368], [-14, 440], [-70, 560], [-190, 590], [-300, 500], [-288, 352], [-172, 226], [-112, 158]],
        top: -12.9, deep: 330, wide: 0.13, rough: 2.0, step: 1.6, rise: [0.02, 60], n: 1000, rows: 190, roll: 16,
      },
      {
        out: [[-74, 30], [-70, 56], [-78, 84], [-100, 104], [-134, 108], [-166, 88], [-172, 52], [-150, 18], [-116, 6], [-90, 12]],
        top: -6.2, deep: 330, wide: 0.14, rough: 1.1, step: 1.1, rise: [0, 60], n: 420, rows: 90, roll: 9,
      },
      {
        out: [[69, 142], [75, 134], [90, 132], [105, 138], [111, 153], [108, 170], [93, 179], [76, 174], [67, 161]],
        top: -51.6, deep: 330, wide: 0.25, rough: 1.3, step: 1.2, rise: [0, 60], n: 520, rows: 190, roll: 5,
      },
      {
        out: [[140, 1084], [265, 1057], [416, 1082], [592, 1071], [756, 1114], [884, 1123], [970, 1247], [882, 1562], [378, 1676], [113, 1487]],
        top: 34, deep: 420, wide: 0.12, rough: 4.6, step: 4, rise: [0.004, 400], n: 560, rows: 110, roll: 30,
      },
      {
        out: [[806, 1141], [934, 1159], [1003, 1210], [1008, 1310], [882, 1336]],
        top: -24.8, deep: 330, wide: 0.15, rough: 4.0, step: 4, rise: [0, 400], n: 220, rows: 60, roll: 20,
      },
      {
        out: [[-18, 936], [108, 900], [238, 972], [270, 1152], [108, 1296], [-72, 1188]],
        top: -113.0, deep: 330, wide: 0.3, rough: 4.6, step: 4, rise: [0, 400], n: 220, rows: 60, roll: 40,
      },
    ],
    // mountains all round: view angle, height of the crest, where they begin and where they stand
    crest: [
      [-180, 90, 90, 420],
      [-120, 200, 260, 1000],
      [-75, 380, 520, 2200],
      [-48, 420, 760, 3000],
      [-34, 360, 1000, 3100],
      [-20, 300, 1500, 3900],
      [-6, 235, 2000, 4700],
      [8, 150, 2500, 5400],
      [22, 40, 3000, 6000],
      [32, -120, 3200, 6200],
      [46, -120, 3000, 6000],
      [62, 200, 1400, 3900],
      [88, 420, 600, 2000],
      [118, 520, 480, 1650],
      [150, 330, 200, 1000],
      [180, 90, 90, 420],
    ],
    // single hills: place, height, width
    hills: [[-491, 783, 0, 210]],
    floor: -330,
    // gulls: middle and radius of their rounds
    birds: [
      [40, -22, 205, 58],
      [-30, 12, 300, 90],
    ],
    // lamps that tint the rock near them: place, colour, strength
    lamps: [
      [88, -45.5, 133, 1, 0.36, 0.08, 110],
      [-132, -2, 48, 1, 0.5, 0.2, 60],
    ],
    // pines: centre, radius, how many, size from and to; near ones get the fine mesh
    pines: [
      { at: [9.5, -4.6], r: 1.0, n: 1, h: [11, 11], near: 1 },
      { at: [15.6, -12.6], r: 1.5, n: 1, h: [12, 15], near: 1 },
      { at: [7.4, -13.2], r: 1.2, n: 1, h: [8, 12], near: 1 },
      { at: [17.5, -3.4], r: 2, n: 2, h: [6, 9], near: 1 },
      { at: [21, -27], r: 9, n: 7, h: [8, 16], near: 1 },
      { at: [-18, -40], r: 22, n: 26, h: [7, 14] },
      { at: [2, 322], r: 9, n: 3, h: [4, 7] },
      { at: [-150, 480], r: 80, n: 70, h: [5, 10] },
      { at: [-491, 783], r: 420, n: 2600, h: [10, 21] },
      { at: [-760, 1370], r: 760, n: 1500, h: [13, 24] },
      { at: [640, -480], r: 600, n: 1300, h: [12, 22] },
    ],
    // a town on the slope opposite, seen from the living room: view angles, distance, number of lights
    town: { yaw: [84, 146], far: [700, 1900], n: 560, up: [-60, 420] },
    lot: [[-387, 756], 50, 20],
  },
  // the telescope: foot, height of the axle above it, scale of the model, slowest and fastest turn in degrees a second
  dish: { at: [-117, -6.2, 56], base: 9.3, axle: 8.2, k: 2, slew: 1.6, low: 16 },
  glsl: glsl('scenes/outpost.glsl'),
};
