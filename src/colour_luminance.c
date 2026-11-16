/* colour_luminance 0x128ae8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The weighted brightness of a colour: a*0.59 + b*0.3 + c*0.11 (verified). */
#include "light.h"

float colour_luminance(float a, float b, float c)
{
    return a * 0.59f + b * 0.3f + c * 0.11f;
}
