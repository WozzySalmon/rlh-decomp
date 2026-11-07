/* static_set 0x1ba050: stores the screen static's id, its two corners
 * (x, y of each), the int c and the strength. */
#include "screenfx.h"
#include "script_actions.h"

void static_set(int id, float *a, float *b, int c, float f)
{
    screen_static.id = id;
    screen_static.corner_a[0] = a[0];
    screen_static.corner_a[1] = a[1];
    screen_static.corner_b[0] = b[0];
    screen_static.corner_b[1] = b[1];
    screen_static.strength = f;
    screen_static.mode = c;
}
