/* vec_rotate_y_table 0x1e2220: rotates v about y by an angle in radians (sin and cos tables); y becomes 0. */
#include "water.h"

void vec_rotate_y_table(RwV3d *v, float angle)
{
    float zero = 0.0f;
    int index = (int)(angle * 2048.0f / 6.2831855f) & TURN_MASK;
    float s = sin_table[index];
    float c = cos_table[index];
    float x = v->x, z = v->z;

    v->z = c * z + s * -x;
    v->x = c * x + s * z;
    v->y = c * zero + s * zero;
}
