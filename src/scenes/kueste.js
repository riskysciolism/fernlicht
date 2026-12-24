SCENES.kueste = {
  id: 'kueste',
  name: 'Türme an der Küste',
  line: 'Drei Betontürme, Stahlbrücken und das Meer im Winter',
  near: 0.2,
  upright: true,
  ui: {
    flow: 'Wellengang',
    depth: 'Höhe',
    walk: 'Rundgang zur Kammer',
    aria: '3D-Ansicht der Küste. Ziehen zum Umsehen, W A S D zum Fliegen, Q und E für ab und auf.',
  },
  sky: { k: 0.24, open: 11.5, above: -999, sun: 0.27, fog: 0.165, reach: 1300, clr: 0.55, rain: 400 },
  steam: [
    [5.2, 28, 110, -0.6],
    [...T1(-10, 45, 65), 0.8],
    [...T1(-39, 64, 100), -0.8],
    [...T1(-2, 20, 83), 0.6],
  ],
  streams: [
    [
      [...T1(-1.75, 31, 23.7), 21.6],
      [-1.4, -1.1, 0.34, 0],
    ],
    [
      [...T1(-1.75, 68.5, 18.7), 17.6],
      [-1.4, -1.1, 0.34, 0],
    ],
    [
      [-143.4, 39.4, 344.1, 39],
      [-3.6, -2.8, 1.5, 0],
    ],
  ],
  // who left the marks: lorries from the coast road to the gate under the lift, turning on the forecourt; the crawler to the pad under the crane and back to where it stands now; one walker to the service door
  tracks: (() => {
    const gate = [24.2, 107.5],
      road = [
        [-9, -135],
        [-6, -90],
        [-3.2, -45],
        [-1.2, -10],
        [0.8, 16],
        [3.2, 38],
        [6.2, 60],
        [10, 76],
        [16, 88],
        [21.5, 97],
        gate,
      ],
      away = [
        gate,
        [25.2, 101],
        [29.5, 94.5],
        [34, 91],
        [35, 86.5],
        [30, 82.5],
        [22, 80],
        [14.5, 72],
        [9, 58],
        [6, 38],
        [3.6, 16],
        [1.2, -10],
        [-1, -45],
        [-4, -90],
        [-7, -135],
      ],
      back = [
        [34, 91],
        [37.5, 95],
        [37.5, 101],
      ],
      pad = [
        [4.4, 46],
        [2.2, 62],
        [-2.5, 78],
        [-6.2, 92],
        [-8.6, 106],
        [-7.6, 120],
        [-5.4, 131],
      ];
    return {
      box: [-24, -136, 46, 142],
      lorry: [
        [road, -0.4, 0.5, 0.55],
        [road, 0.15, 0.85, 1],
        [road, 0.5, 0.4, 0.3],
        [away, 0, 0.75, 0.42],
        [away, 0.9, 0.4, 0.2],
        [
          [...road.slice(0, 6), [9, 60], [17, 74], [27, 82], [32, 88], [31, 94], [26, 98.5], gate],
          1.6,
          0.42,
          0.16,
        ],
        [back, 0, 0.6, 0.25],
      ],
      belts: [
        [[[-3.4, -135], [-1.8, -60], [0.2, 0], [1.6, 24], ...pad], 0.75],
        [[...pad].reverse(), 0.35],
      ],
      steps: [
        [
          [
            [5, -120],
            [4.6, -40],
            [4.4, 10],
            [7, 44],
            [14, 70],
            [25, 88],
            [36, 102],
            [37.2, 111],
            [34.2, 119.4],
          ],
          1,
        ],
        [
          [
            [14, 98.5],
            [18, 101.5],
            [23, 106],
          ],
          0.7,
        ],
        [
          [
            [14, 98],
            [6, 95],
            [0, 93],
            [-3.6, 93],
          ],
          0.7,
        ],
        [
          [
            [33, 95],
            [37, 101],
            [36.5, 110],
            [34, 118],
          ],
          0.6,
        ],
        [
          [
            [-4, 96],
            [-3, 110],
            [-4.5, 127],
          ],
          0.55,
        ],
      ],
      blots: [
        [23, 104, 3.4, 'rgba(60,20,120,.5)', 16],
        [29, 96, 4.5, 'rgba(30,25,70,.4)', 16],
        [-6.4, 94, 2.6, 'rgba(120,20,50,.5)', 12],
        [14, 97, 2.6, 'rgba(40,20,90,.45)', 9],
        [-6, 127, 3, 'rgba(60,20,70,.4)', 9],
        [33.5, 118.5, 1.9, 'rgba(50,20,110,.5)', 8],
        [2.4, 30, 1.1, 'rgba(20,0,120,.5)', 4],
        [5.4, 55, 1.3, 'rgba(20,0,120,.5)', 5],
        [12, 81, 1.6, 'rgba(20,0,120,.5)', 6],
      ],
    };
  })(),
  // the vehicle on errands: size against the parked one, distance of its axles and belts, pause between errands in seconds, places it likes
  rover: {
    scale: 0.88,
    base: 5.9 * 0.88,
    mid: 1.0,
    track: 3.58 * 0.88,
    reach: 2.75,
    pause: [45, 330],
    spots: [
      [30, 88],
      [21, 84],
      [-9, 104],
      [-8, 44],
      [10, 40],
      [6, -40],
      [13, 66],
    ],
  },
  clouds: { y: [58, 190], size: 470, density: 0.024, th: 0.672, wind: 1, calm: 2.2, reach: 900 }, // drifting banks: heights, size of a bank, density, how rare
  lampK: 2,
  damp: 0.1,
  crust: 0.8,
  rust: 0.16,
  tint: [0.6, 0.98, 1.34],
  south: 128,
  far: 1600,
  height: [1, 420],
  volume: {
    cells: [104, 96, 112],
    columns: 13,
    warp: [
      [24.0, 36.0, 0.598455, 5.772379],
      [5.0, 16.0, 0.147675, 5.350712],
      [120.0, 38.0, 0.365217, 5.770269],
    ],
  },
  shadow: { min: [-265, -6, -20], max: [215, 300, 470], reach: 420 },
  air: [180, 420],
  glow: null,
  views: {
    Überblick: { x: 0, y: 3.05, z: 0, yaw: 0, pitch: 0.4154 },
    Brandung: look(-16, 1.9, 34, -75, 3.5, 176),
    Diensttür: lookT(T1(-11, 16, 3.9), T1(0, 35.4, 4.5)),
    Raupenfahrzeug: look(-6.9, 3.5, 64.9, -1.9, 2.75, 76.4),
    Schacht: { ...lookT(T1(11.5, 39.5, 3.9), T1(20.5, 31, 17)), cut: 1 },
    Kammer: { ...lookT(T1(7.4, 43.0, 14.67 + 1.62), T1(2.0, 40.0, 14.67 + 1.0)), cut: 1 },
    Gleishalle: { ...lookT(T1(33, 63.5, 81), T1(-20, 56, 82)), cut: 1 },
    Ladebühne: lookT(T1(-29.5, 60.8, 80.6), T1(2, 57, 83.5)),
    'Auf der Brücke': look(-50, 85.5, 174, -6, 84, 117),
    Sternenhimmel: look(-34, 4, 8, -120, 96, 150),
    'Von oben': look(-215, 172, 95, -20, 62, 190),
  },
  walk: [
    [-1, 2.7, 18],
    [1.5, 2.8, 30],
    [9, 3.0, 76],
    [14, 3.5, 92],
    [27, 3.7, 96],
    T1(-7, 17, 3.7),
    T1(-4, 29, 3.7),
    T1(-2.6, 34.4, 3.7),
    T1(-1, 35, 3.65),
    T1(5, 35, 3.65),
    T1(10.5, 33.5, 3.65),
    T1(11.2, 29.2, 3.65),
    T1(11.8, 28.0, 3.75),
    ...[0, 1, 2].flatMap(f => [step1(f)]),
    T1(8.6, 41.65, 14.67 + 1.65),
    T1(6.2, 41.6, 14.67 + 1.65),
    T1(5.2, 41.2, 14.67 + 1.65),
  ],
  inside(c) {
    const [a, b] = inT1(c);
    return (
      (a > -0.6 && a < 9 && b > 33.4 && b < 36.6 && c.y < 6) ||
      (a > 8.6 && a < 25.4 && b > 26.6 && b < 43.4 && c.y < 97) ||
      (a > 1 && a < 8.8 && b > 37.8 && b < 43.8 && c.y > 14 && c.y < 18) ||
      (a > 3 && a < 40 && b > 43 && b < 68 && c.y > 77 && c.y < 93)
    );
  },
  bounds(c, floor) {
    c.x = Math.max(-600, Math.min(240, c.x));
    c.z = Math.max(-120, Math.min(900, c.z));
    c.y = Math.max(floor(c.x, c.z) + 1.1, Math.min(420, c.y));
  },
  water: c => Math.hypot(Math.max(0, c.x + 22), c.y * 0.6),
  surf: true,
  tide: true,
  ground: { gx: [-2100, 760, -24, 34], gz: [-420, 2300, 34, 42], n: 300 },
  rail: [
    T1(37, 58, 80.4),
    T1(-34, 58, 80.4),
    [-191.5, 80.4, 354.9],
    [-521.5, 80.4, 778.9],
    [-480.4, 80.4, 810.8],
  ],
  glsl: glsl('scenes/kueste.glsl'),
};
