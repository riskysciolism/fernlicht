// Two parts: SCENES describes the places; everything below (renderer, sun, moon, weather, air traffic, glass, sound, controls)
// reads only these entries. A further scene brings its geometry, its light volume and a block like these.
const look = (x, y, z, tx, ty, tz) => {
  const a = tx - x,
    b = ty - y,
    c = tz - z;
  return { x, y, z, yaw: Math.atan2(a, c), pitch: Math.atan2(b, Math.hypot(a, c)) };
};
const T1 = (a, b, y) => [55 + 0.789084 * a - 0.614285 * b, y, 94 + 0.614285 * a + 0.789084 * b],
  inT1 = c => {
    const x = c.x - 55,
      z = c.z - 94;
    return [x * 0.789084 + z * 0.614285, -x * 0.614285 + z * 0.789084];
  };
const lookT = (p, q) => look(...p, ...q);
const STAIR = 76 / 18,
  step1 = f => {
    const C = [
        [9, 27],
        [25, 27],
        [25, 43],
        [9, 43],
      ],
      I = [
        [1, 1],
        [-1, 1],
        [-1, -1],
        [1, -1],
      ],
      n = (f + 1) & 3;
    return T1(C[n][0] + I[n][0] * 1.45, C[n][1] + I[n][1] * 1.45, 2 + (f + 1) * STAIR + 1.65);
  };
const SCENES = {};
