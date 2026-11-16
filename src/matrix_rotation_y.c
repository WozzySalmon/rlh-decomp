/* matrix_rotation_y 0x1b8930: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since cos is read
 * before sin and the stores are in the original's order, pos.w's 1.0 last).
 * Sets m to a rotation about the y axis by `angle` table steps (2048 to a turn).
 * right is (cos, 0, -sin), up (0, 1, 0), at (sin, 0, cos) (verified: the tables and the stores). Every word of those
 * rows is written: the fourth word of each takes the zero the original has just stored at up.x (it reads that word
 * back and copies it, verified from the words), the rest of each row gets its own constant or the table value, and
 * pos.w is 1.0. pos.x, y and z are left as they were, and item_draw_viewer zeroes the position row itself after the
 * call, so the caller's translation survives. The angle is masked to the table's 2048 entries. cos is read before
 * sin, and the stores are written in the original's own order, pos.w's 1.0 last (verified: every word). */
#include "maths.h"

void matrix_rotation_y(RwMatrix *m, int angle)
{
    float c = cos_table[angle & TURN_MASK];
    float *f = (float *)m;
    float s = sin_table[angle & TURN_MASK];

    f[4] = 0.0f;      /* up.x, the word the three w slots below copy */
    f[0] = c;         /* right.x */
    f[8] = s;         /* at.x */
    f[1] = 0.0f;      /* right.y */
    f[5] = 1.0f;      /* up.y */
    f[9] = 0.0f;      /* at.y */
    f[6] = 0.0f;      /* up.z */
    f[2] = -s;        /* right.z */
    f[10] = c;        /* at.z */
    f[11] = f[4];     /* at.w (pad2) */
    f[7] = f[4];      /* up.w (pad1) */
    f[3] = f[4];      /* right.w (flags) */
    f[15] = 1.0f;     /* pos.w */
}
