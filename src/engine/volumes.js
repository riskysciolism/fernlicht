// ----- light volumes: six stacked atlases of 137 horizontal slices
const bmp = await createImageBitmap(png, { colorSpaceConversion: 'none', premultiplyAlpha: 'none' });
const k2 = document.createElement('canvas');
k2.width = bmp.width;
k2.height = bmp.height;
const x2 = k2.getContext('2d', { willReadFrequently: true });
x2.drawImage(bmp, 0, 0);
const [NX, NY, NZ] = SCENE.volume.cells,
  TC = SCENE.volume.columns,
  W = NX * TC,
  AH = NZ * Math.ceil(NY / TC),
  px = x2.getImageData(0, 0, W, AH * 6).data,
  vol = [0, 1, 2].map(() => new Uint8Array(NX * NY * NZ * 4)),
  who = new Uint8Array(NX * NY * NZ * 6);
k2.width = 1;
for (let y = 0, o = 0; y < NY; y++)
  for (let z = 0; z < NZ; z++) {
    let i = ((((y / TC) | 0) * NZ + z) * W + (y % TC) * NX) * 4;
    const s = AH * W * 4;
    for (let x = 0; x < NX; x++, o += 4, i += 4)
      for (let c = 0; c < 3; c++) {
        vol[0][o + c] = px[i + c];
        vol[1][o + c] = px[i + s + c];
        vol[2][o + c] = px[i + 2 * s + c];
        if (!c) {
          vol[1][o + 3] = px[i + 3 * s];
          vol[0][o + 3] = px[i + 3 * s + 1];
        }
        const w = (o / 4) * 6 + c;
        who[w] = px[i + 4 * s + c];
        who[w + 3] = Math.round(px[i + 5 * s + c] / 10);
      }
  }
const tex = (t, u) => {
  const x = gl.createTexture();
  gl.activeTexture(gl.TEXTURE0 + u);
  gl.bindTexture(t, x);
  return x;
};
vol.forEach((d, i) => {
  tex(gl.TEXTURE_3D, i);
  gl.texImage3D(gl.TEXTURE_3D, 0, gl.RGBA8, NX, NZ, NY, 0, gl.RGBA, gl.UNSIGNED_BYTE, d);
  for (const p of [gl.TEXTURE_WRAP_S, gl.TEXTURE_WRAP_T, gl.TEXTURE_WRAP_R])
    gl.texParameteri(gl.TEXTURE_3D, p, gl.CLAMP_TO_EDGE);
  gl.texParameteri(gl.TEXTURE_3D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
});
{
  const b = await createImageBitmap(pan, { colorSpaceConversion: 'none' });
  tex(gl.TEXTURE_2D, 8);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, gl.RGBA, gl.UNSIGNED_BYTE, b);
  gl.generateMipmap(gl.TEXTURE_2D);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
  const an = gl.getExtension('EXT_texture_filter_anisotropic');
  if (an)
    gl.texParameterf(
      gl.TEXTURE_2D,
      an.TEXTURE_MAX_ANISOTROPY_EXT,
      Math.min(LITE ? 2 : 8, gl.getParameter(an.MAX_TEXTURE_MAX_ANISOTROPY_EXT)),
    );
}
// ----- tileable fractal noise, stretched to a full 0..1 range per channel
{
  let sd = 9157;
  const rnd = () => (sd = (sd * 16807) % 2147483647) / 2147483647;
  const n = 256,
    d = new Uint8Array(n * n * 4);
  for (let c = 0; c < 4; c++) {
    const f = new Float32Array(n * n);
    for (let o = 0, g = c == 2 ? 16 : 8, a = 1; g <= 128; g *= 2, a *= 0.55, o++) {
      const l = Float32Array.from({ length: g * g }, rnd),
        s = n / g;
      for (let y = 0; y < n; y++)
        for (let x = 0; x < n; x++) {
          let X = (x / s) | 0,
            Y = (y / s) | 0,
            u = x / s - X,
            v = y / s - Y;
          u = u * u * (3 - 2 * u);
          v = v * v * (3 - 2 * v);
          const X1 = (X + 1) % g,
            Y1 = (Y + 1) % g;
          f[y * n + x] +=
            a *
            ((l[Y * g + X] * (1 - u) + l[Y * g + X1] * u) * (1 - v) +
              (l[Y1 * g + X] * (1 - u) + l[Y1 * g + X1] * u) * v);
        }
    }
    let m = 0,
      q = 0;
    for (const v of f) m += v;
    m /= n * n;
    for (const v of f) q += (v - m) ** 2;
    q = Math.sqrt(q / n / n);
    for (let i = 0; i < n * n; i++)
      d[i * 4 + c] = Math.max(0, Math.min(255, (0.5 + ((f[i] - m) / q) * 0.17) * 255));
  }
  tex(gl.TEXTURE_2D, 3);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, n, n, 0, gl.RGBA, gl.UNSIGNED_BYTE, d);
  gl.generateMipmap(gl.TEXTURE_2D);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
  const an = gl.getExtension('EXT_texture_filter_anisotropic');
  if (an)
    gl.texParameterf(
      gl.TEXTURE_2D,
      an.TEXTURE_MAX_ANISOTROPY_EXT,
      Math.min(LITE ? 2 : 8, gl.getParameter(an.MAX_TEXTURE_MAX_ANISOTROPY_EXT)),
    );
}
// ----- a cube of tileable noise for the clouds
{
  const n = 64,
    d = new Uint8Array(n ** 3),
    f = new Float32Array(n ** 3);
  let sd = 5381;
  const rnd = () => (sd = (sd * 16807) % 2147483647) / 2147483647;
  for (let g = 4, a = 1; g <= 32; g *= 2, a *= 0.5) {
    const l = Float32Array.from({ length: g ** 3 }, rnd),
      s = n / g,
      sm = t => t * t * (3 - 2 * t);
    for (let z = 0, o = 0; z < n; z++) {
      const Z = (z / s) | 0,
        c = sm(z / s - Z),
        Z1 = (Z + 1) % g;
      for (let y = 0; y < n; y++) {
        const Y = (y / s) | 0,
          b = sm(y / s - Y),
          Y1 = (Y + 1) % g;
        for (let x = 0; x < n; x++, o++) {
          const X = (x / s) | 0,
            u = sm(x / s - X),
            X1 = (X + 1) % g,
            q = (A, B) => l[(A * g + B) * g + X] * (1 - u) + l[(A * g + B) * g + X1] * u;
          f[o] +=
            a * ((q(Z, Y) * (1 - b) + q(Z, Y1) * b) * (1 - c) + (q(Z1, Y) * (1 - b) + q(Z1, Y1) * b) * c);
        }
      }
    }
  }
  let m = 0,
    q = 0;
  for (const v of f) m += v;
  m /= f.length;
  for (const v of f) q += (v - m) ** 2;
  q = Math.sqrt(q / f.length);
  for (let i = 0; i < f.length; i++) d[i] = Math.max(0, Math.min(255, (0.5 + ((f[i] - m) / q) * 0.17) * 255));
  tex(gl.TEXTURE_3D, 15);
  gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
  gl.texImage3D(gl.TEXTURE_3D, 0, gl.R8, n, n, n, 0, gl.RED, gl.UNSIGNED_BYTE, d);
  gl.pixelStorei(gl.UNPACK_ALIGNMENT, 4);
  gl.texParameteri(gl.TEXTURE_3D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
}
