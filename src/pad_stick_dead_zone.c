/* pad_stick_dead_zone 0x1ab938: maps a raw stick byte (centre 127.5) to a signed integer with the dead zone cut out, scaled so the edge reaches 128; written to *out as a truncated integer (verified). */
#include "input.h"

void pad_stick_dead_zone(int *out, int raw)
{
    float centre = 127.5f;
    float d = (float)raw - centre;
    float v;

    if (d < 0.0f)
        d = -d;
    v = d - pad_stick_dead_zone_width;
    if (v < 0.0f)
        v = 0.0f;
    else
        v = v * 128.0f / (centre - pad_stick_dead_zone_width);
    if (raw < 128)
        v = -v;
    *out = (int)v;
}
