/* static_view_frame_init 0x1d3460: UNCHECKED (match_check.py: NO MATCH, 37 words differ, ours 47 words, original
 * 47; the float stores are the original's (zero through one register, 1.0 and -1.0 shared) but the address
 * registers and the store schedule differ).
 * Static constructor of the static view record: position (207, 15, 59), up (0, 1, 0), down (0, -1, 0), at (0, 0,
 * 1), the other vectors zero (verified from the stores; the roles are inferred). */
#include "screenfx.h"

static inline void set(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void static_view_frame_init(void)
{
    set(&static_view_position, 207.0f, 15.0f, 59.0f);
    set(&static_view_up, 0.0f, 1.0f, 0.0f);
    set(&static_view_down, 0.0f, -1.0f, 0.0f);
    set(&static_view_zero_c, 0.0f, 0.0f, 0.0f);
    set(&static_view_zero_b, 0.0f, 0.0f, 0.0f);
    set(&static_view_zero_a, 0.0f, 0.0f, 0.0f);
    set(&static_view_at, 0.0f, 0.0f, 1.0f);
}
