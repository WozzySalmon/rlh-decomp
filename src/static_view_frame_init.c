/* static_view_frame_init 0x1d3460: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * seven set() calls in the order down, zero_c, zero_b, zero_a, position, at, up are the order that makes cc1
 * schedule the stores, pick the address registers and load 0, -1, 15 and 1.0 exactly as the original does (the
 * seven vectors are independent, so the order changes nothing the function does)).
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
    /* The order of the calls is shaping only: the seven vectors are
     * independent, and only this one makes cc1 emit the original's store
     * order, address registers and constants (verified). */
    set(&static_view_down, 0.0f, -1.0f, 0.0f);
    set(&static_view_zero_c, 0.0f, 0.0f, 0.0f);
    set(&static_view_zero_b, 0.0f, 0.0f, 0.0f);
    set(&static_view_zero_a, 0.0f, 0.0f, 0.0f);
    set(&static_view_position, 207.0f, 15.0f, 59.0f);
    set(&static_view_at, 0.0f, 0.0f, 1.0f);
    set(&static_view_up, 0.0f, 1.0f, 0.0f);
}
