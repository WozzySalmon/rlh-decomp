/* matrix_look_at 0x1b75e0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the at and up rows
 * read through two pointer locals (s0 and s1, across the normalizes) and the straight-up arm's stores written
 * right row, then up, then at).
 * A matrix at `eye` looking at `target`: at =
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
        m->right.x = 1.0f;
        m->right.y = 0.0f;
        m->right.z = 0.0f;
        m->up.z = -1.0f;
        m->up.x = 0.0f;
        m->up.y = 0.0f;
        m->at.x = 0.0f;
        m->at.y = 1.0f;
        m->at.z = 0.0f;
        return 1;
    }
    m->up.x = up->x;
    m->up.y = up->y;
    m->up.z = up->z;
    {
        /* The at and up rows are read through pointers to them (the original
         * keeps their addresses in s0 and s1, across the normalizes). */
        RwV3d *at = &m->at;
        RwV3d *upv = &m->up;

        m->right.x = upv->y * at->z - upv->z * at->y;
        m->right.y = upv->z * at->x - upv->x * at->z;
        m->right.z = upv->x * at->y - upv->y * at->x;
        upv->x = at->y * m->right.z - at->z * m->right.y;
        upv->y = at->z * m->right.x - at->x * m->right.z;
        upv->z = at->x * m->right.y - at->y * m->right.x;
        vec3_normalize_unguarded(&m->right);
        vec3_normalize_unguarded(upv);
        vec3_normalize_unguarded(at);
    }
    return 1;
}
