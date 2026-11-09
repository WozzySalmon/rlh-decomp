/* debug_draw_sphere_white 0x1ab4f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Draws a debug sphere in white: debug_draw_sphere with colour 255, 255, 255 (the port's note, verified from the words; the first two parameters are passed on,
 * and the original tail-calls with the three colour values in a1-a3, so the parameters a0 (centre) and a1 (radius) are inferred from the callers). */
#include "system.h"

void debug_draw_sphere_white(RwV3d *centre, float radius)
{
    debug_draw_sphere(centre, 255, 255, 255, radius);
}
