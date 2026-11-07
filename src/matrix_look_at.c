/* matrix_look_at 0x1b75e0: a matrix at `eye` looking at `target`: at =
 * target - eye, up = `up`, right = up x at, up = at x right, each row
 * normalized. Straight up or down (at.x and at.z both 0): right (1,0,0),
 * up (0,0,-1), at (0,1,0). Returns 1 either way. */
#include "maths.h"

int matrix_look_at(RwMatrix *m, RwV3d *eye, RwV3d *target, RwV3d *up)
{
    m->pos.x = eye->x;
    m->pos.y = eye->y;
    m->pos.z = eye->z;
    m->at.x = target->x - eye->x;
    m->at.y = target->y - eye->y;
    m->at.z = target->z - eye->z;
    if (m->at.x == 0.0f && m->at.z == 0.0f) {
        m->at.z = 0.0f;
        m->up.z = -1.0f;
        m->at.y = 1.0f;
        m->right.x = 1.0f;
        m->right.y = 0.0f;
        m->right.z = 0.0f;
        m->up.x = 0.0f;
        m->up.y = 0.0f;
        m->at.x = 0.0f;
        return 1;
    }
    m->up.x = up->x;
    m->up.y = up->y;
    m->up.z = up->z;
    m->right.x = m->up.y * m->at.z - m->up.z * m->at.y;
    m->right.y = m->up.z * m->at.x - m->up.x * m->at.z;
    m->right.z = m->up.x * m->at.y - m->up.y * m->at.x;
    m->up.x = m->at.y * m->right.z - m->at.z * m->right.y;
    m->up.y = m->at.z * m->right.x - m->at.x * m->right.z;
    m->up.z = m->at.x * m->right.y - m->at.y * m->right.x;
    vec3_normalize_unguarded(&m->right);
    vec3_normalize_unguarded(&m->up);
    vec3_normalize_unguarded(&m->at);
    return 1;
}
