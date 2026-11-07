/* light_current_colour 0x1e86a0: a packed colour (bytes 0xBBGGRR) times an intensity / 255 as a float RGBA in *out, alpha 1.0; returns out. */
#include "light.h"

RwV3d *light_current_colour(RwV3d *out, int colour, float intensity)
{
    unsigned int c = colour;
    float scale = intensity * 0.0039215689f;   /* 0x3b808081 = 1 / 255 */
    float *v = (float *)out;

    v[0] = (float)(c & 0xff) * scale;
    v[1] = (float)((c & 0xff00) >> 8) * scale;
    v[2] = (float)((c & 0xff0000) >> 16) * scale;
    v[3] = 1.0f;
    return out;
}
