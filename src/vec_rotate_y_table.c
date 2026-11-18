/* vec_rotate_y_table 0x1e2220: byte for byte the original's (match_check.py: MATCH, 2026-11-16, local RwV3d
 * structs (flattened copy, quarter-turn copy, result, cos and sin products, declared in the frame's slot order)
 * keep every product and sum stored to its slot as the original does).
 * Rotates v about y by an angle in radians (sin and cos tables); y becomes 0. */
#include "water.h"

void vec_rotate_y_table(RwV3d *v, float angle)
{
    /* The original keeps all five vectors in its frame (nothing reads the
     * ca/sv/out stores): the flattened copy, the quarter-turn copy, the
     * result, and cos/sin times each of the two. */
    RwV3d vec, perp, out, ca, sv;
    float s, c;
    int index;

    index = (int)(angle * 2048.0f / 6.2831855f) & TURN_MASK;
    c = cos_table[index];
    s = sin_table[index];
    vec.x = v->x;
    vec.y = 0.0f;
    vec.z = v->z;
    perp.x = vec.z;
    perp.y = 0.0f;
    perp.z = -vec.x;
    ca.x = c * vec.x;
    ca.y = c * vec.y;
    ca.z = c * vec.z;
    sv.x = s * perp.x;
    sv.y = s * perp.y;
    sv.z = s * perp.z;
    out.x = ca.x + sv.x;
    out.y = ca.y + sv.y;
    out.z = ca.z + sv.z;
    v->z = out.z;
    v->y = out.y;
    v->x = out.x;
}
