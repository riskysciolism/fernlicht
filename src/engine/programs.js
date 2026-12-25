// ----- painted signs
{
  const c = document.createElement('canvas');
  c.width = 1024;
  c.height = 512;
  const x = c.getContext('2d'),
    W = '#e9e4d6',
    O = '#e08a2c',
    T = [
      '07',
      '12',
      'A3',
      'SCHACHT 2',
      'EBENE 0',
      '→ B',
      'TIEFE 130 m',
      'STEG 1',
      'TURBINE',
      'VENTIL 4',
      'AUSGANG',
      '48,7',
      'KEIN ZUTRITT',
      'TUNNEL →',
    ];
  x.textAlign = 'center';
  x.textBaseline = 'middle';
  T.forEach((t, i) => {
    const X = (i % 4) * 256,
      Y = (i >> 2) * 128,
      w = i === 12 || i === 10;
    x.fillStyle = w ? O : W;
    let z = 104;
    do x.font = '700 ' + z + 'px "Barlow Semi Condensed","Arial Narrow",Arial,sans-serif';
    while (x.measureText(t).width > 216 && (z -= 4));
    x.fillText(t, X + 128, Y + 68);
    x.strokeStyle = w ? O : W;
    x.lineWidth = 5;
    if (i % 3 !== 1) x.strokeRect(X + 10, Y + 10, 236, 108);
  });
  x.save();
  x.beginPath();
  x.rect(512, 384, 256, 128);
  x.clip();
  x.fillStyle = O;
  for (let i = -2; i < 8; i++) {
    x.beginPath();
    x.moveTo(512 + i * 48, 512);
    x.lineTo(536 + i * 48, 512);
    x.lineTo(600 + i * 48, 384);
    x.lineTo(576 + i * 48, 384);
    x.fill();
  }
  x.restore();
  tex(gl.TEXTURE_2D, 12);
  gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, gl.RGBA, gl.UNSIGNED_BYTE, c);
  gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, false);
  gl.generateMipmap(gl.TEXTURE_2D);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
}
// ----- programs: all are handed to the driver at once and only then waited for, so it can build them side by side
const building = [];
const prog = (v, f) => {
  const p = gl.createProgram();
  for (const [t, s] of [
    [gl.VERTEX_SHADER, v],
    [gl.FRAGMENT_SHADER, f],
  ]) {
    const h = gl.createShader(t);
    gl.shaderSource(h, s);
    gl.compileShader(h);
    gl.attachShader(p, h);
  }
  gl.linkProgram(p);
  const P = { p, u: {} };
  building.push(P);
  return P;
};
const finish = ({ p, u }) => {
  if (!gl.getProgramParameter(p, gl.LINK_STATUS))
    throw Error(
      gl
        .getAttachedShaders(p)
        .map(h => gl.getShaderInfoLog(h))
        .join('\n')
        .trim() || gl.getProgramInfoLog(p),
    );
  const n = gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS);
  gl.useProgram(p);
  for (let i = 0; i < n; i++) {
    const a = gl.getActiveUniform(p, i);
    u[a.name] = gl.getUniformLocation(p, a.name);
  }
  for (const [k, s] of Object.entries({
    L1: 0,
    L2: 1,
    L3: 2,
    N: 3,
    A: 4,
    B: 5,
    C: 6,
    Z: 4,
    G: 8,
    SM: 9,
    Q0: 10,
    Q1: 11,
    SG: 12,
    CN: 15,
  }))
    if (u[k]) gl.uniform1i(u[k], s);
};
const G = s => COMMON + s;
const PP = prog(G(VS_P), G(FS_P)),
  PW = SCENE.falls && prog(G(VS_W), G(FS_W)),
  PS = SCENE.falls && prog(G(VS_S), G(FS_S)),
  PR = prog(G(VS_R), G(FS_R)),
  PQ = SCENE.ground && prog(G(VS_H), G(FS_H)),
  PJ = prog(G(VS_J), G(FS_J)),
  PL = prog(VS_Q, G(FS_L)),
  PE = prog(G(VS_E), G(FS_E)),
  PV = SCENE.steam && prog(G(VS_V), G(FS_V)),
  PZ = prog(G(VS_P), G('out vec4 o;void main(){o=vec4(1);}')),
  PF = prog(VS_Q, G(FS_F)),
  PK = prog(VS_Q, G(FS_K)),
  PA = !LITE && prog(VS_Q, G(FS_A)),
  PX = prog(VS_Q, FS_X),
  PC = prog(VS_Q, FS_C),
  PD = prog(VS_Q, FS_D),
  PU = prog(VS_Q, FS_U),
  PT = prog(VS_Q, FS_T),
  PG = SCENE.ground && prog(G(VS_G), G(FS_G)),
  PB = SCENE.ground && prog(G(VS_B), G(FS_B)),
  PM = SCENE.rover && prog(VS_M, FS_M),
  PO = SCENE.land && prog(G(VS_O), G(FS_O)),
  PBI = SCENE.land && prog(G(VS_BI), G(FS_BI)),
  PRK = SCENE.land && prog(VS_Q, G(FS_RK)),
  PN = SCENE.land && prog(G(VS_N), G(FS_N)),
  PI2 = SCENE.land && prog(G(VS_I), G(FS_I)),
  PH = SCENE.room && prog(G(VS_PIC), G(FS_PIC)),
  PGL = SCENE.room && prog(G(VS_PANE), G(FS_PANE)),
  PY = SCENE.streams && prog(G(VS_Y), G(FS_Y));
{
  const ext = gl.getExtension('KHR_parallel_shader_compile');
  while (ext && !building.every(P => gl.getProgramParameter(P.p, ext.COMPLETION_STATUS_KHR))) {
    await new Promise(r => setTimeout(r, 15));
    if (dead) return;
  }
  building.forEach(finish);
}
