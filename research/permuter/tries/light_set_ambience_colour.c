/* light_set_ambience_colour: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/light_set_ambience_colour.c had 11 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void light_set_ambience_colour(void *light, int colour, float intensity)
{
  RwV3d rgb;
  if (light)
  {
    light_current_colour(&rgb, colour, intensity);
    rgb.x *= room_ambient_colour[0];
    rgb.y *= room_ambient_colour[1];
    rgb.z *= room_ambient_colour[2];
    RpLightSetColor(light, &rgb);
  }
}
