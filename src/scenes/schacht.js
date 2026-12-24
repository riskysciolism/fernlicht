SCENES.schacht = {
  id: 'schacht',
  name: 'Kaskade im Schacht',
  line: 'Ein Wasserfall in einem stillgelegten Industrieschacht',
  near: 0.1,
  ui: {
    flow: 'Wasser',
    depth: 'Tiefe',
    walk: 'Rundgang zum Tunnel',
    aria: '3D-Ansicht des Schachts. Ziehen zum Umsehen, W A S D zum Fliegen, Q und E für ab und auf.',
  },
  sky: { k: 1, open: 20, above: 46, sun: 1, fog: 0.052, reach: 230, clr: 0.45, rain: 97 },
  steam: [
    [17.6, 2.6, -66.4, 1.8],
    [-4, 0.9, -20.1, -0.6],
    [-28, 2.6, -62.6, 1.8],
    [21, 11.5, -62, 1.8],
  ],
  clouds: { y: [20, 92], size: 230, density: 0.026, th: 0.665, wind: 0.35, calm: 0.9, reach: 260 },
  damp: 0.46,
  crust: 0,
  rust: 0.55,
  tint: [1, 1, 1],
  // what only this place has: rooms, the soaked roof, spray from the fall, how thick the haze is where
  glsl: glsl('scenes/schacht.glsl'),
  south: -15, // view angle of true south, sets sun, moon, stars and flights
  far: 420, // draw distance; the sky's flights sit just inside it
  height: [-130, 95], // range of the depth slider
  volume: { min: [-70, -140, -77], size: [140, 239.75, 122.5], cells: [80, 137, 70], columns: 13 }, // baked light
  shadow: { min: [-79, -75, -82], max: [79, 126, 14], reach: 190 }, // box that receives and casts sun shadows
  air: [46, 112], // above the first height haze thins out, above the second the air is clear
  glow: [-118, 55], // height where the light from below fades, and over which span
  views: {
    Überblick: look(42, 5.8, -29.2, 0, 11.7, -29.2),
    Steg: look(0, 3.4, -58.5, 0, -1.2, -15),
    'Im Haus': { ...look(3.9, -2.35, -17.4, -2, -2.8, -8), cut: 1 },
    Tunnel: { ...look(-2.5, -2.4, 8.6, 25, -2.3, 8), cut: 1 },
    Dammkrone: look(34, 63, 26, -14, 30, -36),
    Sternenhimmel: look(20, -5, -42, 6, 46, -2),
    Abgrund: look(34, -34, -34, 4, -92, -8),
  },
  walk: [
    [9, 1.8, -62],
    [1.5, 1.8, -60],
    [0, 1.8, -55.6],
    [0, -2.4, -48.2],
    [0, -2.4, -24],
    [0, -2.45, -20.8],
    [-2.7, -2.45, -18],
    [-3.5, -2.45, -15],
    [-2.3, -2.45, -11.6],
    [0, -2.45, -9],
    [0, -2.45, -2],
    [0, -2.45, 3.5],
    [2, -2.45, 7.6],
    [8, -2.45, 8.2],
    [19.6, -2.45, 7.6],
    [32, -2.45, 8],
    [42, -2.45, 8.2],
    [46, -2.45, 11],
    [47, -2.45, 17],
    [47, -2.45, 27],
  ],
  falls: [
    [[14, 36, 48.7, -1.2], [0, -3.6, 1.1, 1], [1.3, 0.5, -0.3, -1.1], 9000],
    [[0, 9, 4, 0], [1.15, 1.5708, 0, 0.6], [0.5, -0.5], 5200, 1],
    [[-39.2, 0.9, -19, -35], [1.6, 1.5, 0.5, 0.8], [0.4, -0.4], 500],
    [[46, 0.9, -19, -26.6], [-1.9, 1.1, 0.5, 0.8], [0.4, -0.4], 500],
  ],
  // indoors: muffled sound, eyes adapt
  inside: c =>
    (c.z > 0.2 && c.y < 2.3) ||
    (c.y > -4.7 && c.y < -0.4 && (Math.hypot(c.x, c.z + 15) < 6.4 || (Math.abs(c.x) < 2.3 && c.z > -9.5))),
  bounds(c) {
    c.x = Math.max(-79, Math.min(79, c.x));
    c.z = Math.max(-79, Math.min(c.y > 49 ? 110 : 43, c.z));
    c.y = Math.max(-132, Math.min(95, c.y));
  },
  // distance to the loudest water
  water: c => Math.hypot(Math.max(0, Math.abs(c.x - 14) - 34) * 0.7, (c.z + 11) * 0.7, Math.max(0, c.y - 48)),
};
