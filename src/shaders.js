let SCENE = SCENES.schacht;
// true while the light version for phones runs; main() decides, shaders see it as LITE
let LITE = false;
function shaders() {
  const vec = (a, b = a => a) => 'vec3(' + [a[0], a[2], a[1]].map(v => b(v).toFixed(3)) + ')';
  // world position -> place in the baked light volume, either warped (asinh per axis) or linear
  const mapToVolume = SCENE.volume.warp
    ? (w =>
        `return vec3(${[w[0], w[2], w[1]].map((a, i) => `${a[2]}+asinh((p.${'xzy'[i]}-(${a[0].toFixed(3)}))/${a[1].toFixed(3)})/${a[3]}`)});`)(
        SCENE.volume.warp,
      )
    : SCENE.volume.open
      ? // a volume that covers only a house: everything else stands under the open sky of its upper corner
        `vec3 q=(p.xzy-${vec(SCENE.volume.min)})/${vec(SCENE.volume.size)};return any(lessThan(q,vec3(0)))||any(greaterThan(q,vec3(1)))?vec3(.008,.008,.985):q;`
      : `return (p.xzy-${vec(SCENE.volume.min)})/${vec(SCENE.volume.size)};`;
  const COMMON = glsl('shaders/common.glsl');
  const VS_P = glsl('shaders/solid.vert.glsl'); // coplanar boxes carry a rank in r, higher ranks win the depth test
  // only scenes with a furnished room pay for its materials
  const ROOM_LIGHT = glsl('shaders/room-light.glsl');
  const ROOM = SCENE.room ? glsl('shaders/room.glsl') : '';
  const FS_P = glsl('shaders/solid.frag.glsl');
  const VS_W = glsl('shaders/waterfall.vert.glsl');
  const FS_W = glsl('shaders/waterfall.frag.glsl');
  const VS_S = glsl('shaders/spray.vert.glsl');
  const FS_S = glsl('shaders/spray.frag.glsl');
  const VS_V = glsl('shaders/steam.vert.glsl');
  const FS_V = glsl('shaders/steam.frag.glsl');
  const FS_L = glsl('shaders/visibility.frag.glsl');
  const VS_J = glsl('shaders/jet.vert.glsl');
  const FS_J = glsl('shaders/jet.frag.glsl');
  const VS_E = glsl('shaders/halo.vert.glsl');
  const FS_E = glsl('shaders/halo.frag.glsl');
  const VS_R = glsl('shaders/precip.vert.glsl');
  const FS_R = glsl('shaders/precip.frag.glsl');
  const VS_Q = glsl('shaders/quad.vert.glsl');
  const FS_F = glsl('shaders/fog.frag.glsl');
  const FS_K = glsl('shaders/sky.frag.glsl');
  const HQ = glsl('shaders/post-common.glsl');
  // contact shading from the depth buffer, two radii
  const FS_A = glsl('shaders/ssao.frag.glsl');
  const FS_C = HQ + glsl('shaders/composite.frag.glsl');
  // blends each frame into a reprojected history, so edges, fog and soft shadows settle without costly oversampling
  const FS_X = HQ + glsl('shaders/taa.frag.glsl');
  const FS_D = HQ + glsl('shaders/bloom-down.frag.glsl');
  const FS_U = HQ + glsl('shaders/bloom-up.frag.glsl');
  const FS_T = HQ + glsl('shaders/tonemap.frag.glsl');
  // ---------- land and sea: one grid, drawn twice; the waves follow the depth of the water over the real ground ----------
  const SEA = glsl('shaders/sea-common.glsl');
  const VS_G = SEA + glsl('shaders/ground.vert.glsl');
  const FS_G = SEA + glsl('shaders/ground.frag.glsl');
  const VS_H = SEA + glsl('shaders/splash.vert.glsl');
  const FS_H = glsl('shaders/splash.frag.glsl');
  // low bushes on the dune, bent by the wind
  const VS_B = glsl('shaders/bush.vert.glsl');
  const VS_M = glsl('shaders/print.vert.glsl');
  const FS_M = glsl('shaders/print.frag.glsl');
  const VS_Y = glsl('shaders/stream.vert.glsl');
  const FS_Y = glsl('shaders/stream.frag.glsl');
  const FS_B = glsl('shaders/bush.frag.glsl');
  // high country: rock, pines, distant lamps
  const VS_O = glsl('shaders/land.vert.glsl');
  const FS_O = glsl('shaders/land.frag.glsl');
  const VS_BI = glsl('shaders/bird.vert.glsl');
  const FS_BI = glsl('shaders/bird.frag.glsl');
  const FS_RK = glsl('shaders/rock.frag.glsl');
  const VS_N = glsl('shaders/pine.vert.glsl');
  const FS_N = glsl('shaders/pine.frag.glsl');
  const VS_I = glsl('shaders/town.vert.glsl');
  const FS_I = glsl('shaders/town.frag.glsl');
  // furnished rooms: pictures on screens and paper, panes
  const VS_PIC = glsl('shaders/picture.vert.glsl');
  const FS_PIC = ROOM_LIGHT + glsl('shaders/picture.frag.glsl');
  const VS_PANE = glsl('shaders/pane.vert.glsl');
  const FS_PANE = glsl('shaders/pane.frag.glsl');

  return {
    COMMON,
    VS_H,
    FS_H,
    VS_P,
    FS_P,
    VS_W,
    FS_W,
    VS_S,
    FS_S,
    VS_V,
    FS_V,
    FS_L,
    VS_J,
    FS_J,
    VS_E,
    FS_E,
    VS_R,
    FS_R,
    VS_Q,
    FS_F,
    FS_K,
    HQ,
    FS_A,
    FS_C,
    FS_X,
    FS_D,
    FS_U,
    FS_T,
    VS_G,
    FS_G,
    VS_B,
    FS_B,
    VS_Y,
    FS_Y,
    VS_M,
    FS_M,
    VS_O,
    FS_O,
    FS_RK,
    VS_BI,
    FS_BI,
    VS_N,
    FS_N,
    VS_I,
    FS_I,
    VS_PIC,
    FS_PIC,
    VS_PANE,
    FS_PANE,
  };
}
