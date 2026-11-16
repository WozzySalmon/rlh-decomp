/* light_current_colour 0x1e86a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the colour
 * is built in a zeroed 16-byte RwRGBAReal on the stack (one memset call, which moves the scale to $f20) and copied
 * to out, with the scale computed before the zeroing).
 * A packed colour (bytes 0xBBGGRR) times an intensity / 255 as a float RGBA in *out, alpha 1.0; returns out (the
 * header's comment). out is a 16-byte float RGBA, although include/light.h types it RwV3d * (verified: the
 * original copies 16 bytes to it). */
#include "light.h"
#include "renderware.h"

RwV3d *light_current_colour(RwV3d *out, int colour, float intensity)
{
    float scale = intensity * 0.0039215689f;   /* 0x3b808081 = 1 / 255 */
    RwRGBAReal c = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned int bits = colour;

    c.red = (float)(bits & 0xff) * scale;
    c.green = (float)((bits & 0xff00) >> 8) * scale;
    c.blue = (float)((bits & 0xff0000) >> 16) * scale;
    c.alpha = 1.0f;
    *(RwRGBAReal *)out = c;
    return out;
}
