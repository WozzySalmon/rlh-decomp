/* collision_prop_bounds 0x1a7260: UNCHECKED (match_check.py: NO MATCH, 67 words differ, ours 74 words, original 71; the original builds the five argument pointers early in a2, a3, t0, a1, a0 and writes the matrix copy's y and z through them; ours copies them into t1-t3 first).
 *
 * Debug draw: refreshes the body's bounds, copies its frame's right, up and at rows through temporaries (0x10 apart on the stack), puts the body's position plus (0, size.y / 2, 0) as the centre row, and draws the oriented box (debug_draw_box) with the body's size (+0x70) (verified: the words; the argument roles are inferred). */
#include "collision.h"
#include "system.h"

void collision_prop_bounds(Body *body)
{
    RwMatrix out;
    RwV3d right, up, at, centre, half;
    RwMatrix *m;
    RwV3d *pos, *pu, *pa, *pc;

    body_update_bounds(body);
    m = body->frame;
    pos = &body->pos;
    pu = &out.up;
    pa = &out.at;
    pc = &out.pos;
    right.x = m->right.x;
    right.y = m->right.y;
    right.z = m->right.z;
    up.x = m->up.x;
    up.y = m->up.y;
    up.z = m->up.z;
    at.x = m->at.x;
    at.y = m->at.y;
    at.z = m->at.z;
    half.x = 0.0f;
    half.y = body->size.y * 0.5f;
    half.z = 0.0f;
    centre.x = body->pos.x + half.x;
    centre.y = pos->y + half.y;
    centre.z = pos->z + half.z;
    out.right.x = right.x;
    out.right.y = right.y;
    out.right.z = right.z;
    out.up.x = up.x;
    pu->y = up.y;
    pu->z = up.z;
    out.at.x = at.x;
    pa->y = at.y;
    pa->z = at.z;
    out.pos.x = centre.x;
    pc->y = centre.y;
    pc->z = centre.z;
    debug_draw_box(&out, &body->size, pu, pa, pc);
}
