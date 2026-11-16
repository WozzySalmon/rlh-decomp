/* matrix_from_axes 0x1b89a0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/matrix_from_axes.c)).
 * The three axes become the right, up and at
 * rows; the w column zero and pos_w 1.0; the position is left as it was. */
#include "maths.h"

void matrix_from_axes(RwMatrix *out, RwV3d *x_axis, RwV3d *y_axis, RwV3d *z_axis)
{
    float zero;
    float *o = (float *)out;

    out->right.x = x_axis->x;
    out->up.x = y_axis->x;
    out->at.x = z_axis->x;
    out->right.y = x_axis->y;
    out->up.y = y_axis->y;
    out->at.y = z_axis->y;
    out->right.z = x_axis->z;
    out->up.z = y_axis->z;
    out->at.z = z_axis->z;
    zero = 0.0f;   /* nudge: the last 0 from a variable, its store in a block of its own (the original's order) */
    o[15] = 1.0f;
    o[3] = 0.0f;
    o[11] = 0.0f;
    do {
        o[7] = zero;
    } while (0);
}
