/* light_set_ambience_colour: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/light_set_ambience_colour.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void light_set_ambience_colour(void *light, int colour, float intensity)
{
  RwV3d rgb;
  int new_var;
  if (light)
  {
    new_var = colour;
    light_current_colour(&rgb, new_var, intensity);
    rgb.x *= room_ambient_colour[0];
    rgb.y *= room_ambient_colour[1];
    rgb.z *= room_ambient_colour[2];
    RpLightSetColor(light, &rgb);
  }
}
