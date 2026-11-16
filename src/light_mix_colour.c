/* light_mix_colour 0x127850: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the difference
 * a - b goes through a local RwV3d (stored on the stack, as the original's 16-byte frame)).
 * Out = (b + (a - b) * t) * (u + (1 - u) * t), then times the room
 * ambient colour when `ambient` is set. */
#include "light.h"

void light_mix_colour(RwV3d *a, RwV3d *b, RwV3d *out, int ambient, float t, float unused, float u)
{
    RwV3d d;
    float k;

    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    out->x = b->x + d.x * t;
    out->y = b->y + d.y * t;
    out->z = b->z + d.z * t;
    k = u + (1.0f - u) * t;
    out->x = out->x * k;
    out->y = out->y * k;
    out->z = out->z * k;
    if (ambient) {
        out->x = out->x * room_ambient_colour[0];
        out->y = out->y * room_ambient_colour[1];
        out->z = out->z * room_ambient_colour[2];
    }
}
