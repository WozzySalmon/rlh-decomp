/* automap_material_whiten: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/automap_material_whiten.c had 10 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void *automap_material_whiten(AutomapMaterial *material)
{
  AutomapMaterial *arg = material;
  AutomapMaterial **new_var;
  AutomapColour colour;
  AutomapSurface *surface = &arg->surface;
  surface->ambient = (surface->diffuse = (surface->specular = 0.0f));
  colour.red = 255;
  colour.alpha = arg->colour.alpha;
  colour.green = 255;
  colour.blue = 255;
  arg->colour = colour;
  new_var = &material;
  return *new_var;
}
