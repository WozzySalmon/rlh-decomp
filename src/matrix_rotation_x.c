/* matrix_rotation_x 0x1b88c0: sets m to a rotation about the x axis by `angle` table steps (2048 to a turn).
 * right is (1, 0, 0), up (0, cos, -sin), at (0, sin, cos) (verified: the tables and the stores). Every word of those
 * rows is written: the fourth word of each takes the zero the original has just stored at up.x (it reads that word
 * back and copies it, verified from the words), the rest of each row gets its own constant or the table value, and
 * pos.w is 1.0. pos.x, y and z are left as they were, so the caller's translation survives. The angle is masked to
 * the table's 2048 entries. The words are stored in the original's own order (verified); ours still comes out in a
 * different instruction order, since the compiler schedules these independent stores differently. */
#include "maths.h"

void matrix_rotation_x(RwMatrix *m, int angle)
{
    float s = sin_table[angle & TURN_MASK];
    float c = cos_table[angle & TURN_MASK];
    float *f = (float *)m;

    f[4] = 0.0f;      /* up.x, the word the three w slots below copy */
    f[15] = 1.0f;     /* pos.w */
    f[6] = -s;        /* up.z */
    f[10] = c;        /* at.z */
    f[3] = f[4];      /* right.w (flags) */
    f[0] = 1.0f;      /* right.x */
    f[8] = 0.0f;      /* at.x */
    f[1] = 0.0f;      /* right.y */
    f[5] = c;         /* up.y */
    f[9] = s;         /* at.y */
    f[2] = 0.0f;      /* right.z */
    f[11] = f[4];     /* at.w (pad2) */
    f[7] = f[4];      /* up.w (pad1) */
}
