/* static_set 0x1ba050: Stores the screen static's id, its two corners (x, y of each), the int c and the strength.
 * Written this way to match: each corner pair is one 8-byte struct copy (ldl/ldr then sdl/sdr) and the scalars are
 * stored strength then mode. */
#include "screenfx.h"
#include "script_actions.h"

/* The two corners an 8-byte pair each: the original copies each pair as one unaligned block
 * (ldl/ldr then sdl/sdr), so the source assigns them as 8-byte structs (verified from the words). */
typedef struct Corner {
    float x;
    float y;
} Corner;

void static_set(int id, float *a, float *b, int c, float f)
{
    screen_static.id = id;
    *(Corner *)screen_static.corner_a = *(Corner *)a;
    *(Corner *)screen_static.corner_b = *(Corner *)b;
    screen_static.mode = c;
    screen_static.strength = f;
}
