/* light_mix_colour 0x127850: out = (b + (a - b) * t) * (u + (1 - u) * t), then times the room
 * ambient colour when `ambient` is set. */
#include "light.h"

void light_mix_colour(RwV3d *a, RwV3d *b, RwV3d *out, int ambient, float t, float unused, float u)
{
    float k;

    out->x = b->x + (a->x - b->x) * t;
    out->y = b->y + (a->y - b->y) * t;
    out->z = b->z + (a->z - b->z) * t;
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
