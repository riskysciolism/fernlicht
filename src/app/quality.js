// ---------- quality: phones and tablets get a light version of the same scene, everything else the full one ----------
const HANDHELD = matchMedia('(hover: none) and (pointer: coarse)').matches;
const wantsLite = () => $('qual').value === 'mobile' || ($('qual').value === 'auto' && HANDHELD);
{
  const q = LS.get().qual;
  if (q && [...$('qual').options].some(o => o.value === q)) $('qual').value = q;
  $('qual').onchange = () => {
    LS.set({ qual: $('qual').value });
    // shaders and meshes differ between the two versions, so changing over builds the scene anew
    if (wantsLite() !== LITE) swap(SCENE.id, true);
    else redo?.();
  };
}
