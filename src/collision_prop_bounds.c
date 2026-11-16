/* collision_prop_bounds 0x1a7260: UNCHECKED (match_check.py: NO MATCH, 63 words differ, ours 64 words, original
 * 71; the original keeps only the frame's right row and the up row's x and y in float registers and reloads the
 * rest from the stack copy for the second matrix write, and its two blocks of stores come out in a different
 * order; this version is the same code with every value kept in a register).
 *
 * Debug draw: refreshes the body's bounds, copies its frame's right, up and at rows through temporaries (0x10 apart on the stack), puts the body's position plus (0, size.y / 2, 0) as the centre row, and draws the oriented box (debug_draw_box) with the body's size (+0x70) (verified: the words; the argument roles are inferred). */
#include "collision.h"
#include "system.h"

void collision_prop_bounds(Body *body)
{
    RwMatrix out;
    RwV3d right, up, at, centre, half;
    RwMatrix *m;
    RwV3d *pos;

    body_update_bounds(body);
    m = body->frame;
    pos = &body->pos;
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
    out.up.y = up.y;
    out.up.z = up.z;
    out.at.x = at.x;
    out.at.y = at.y;
    out.at.z = at.z;
    out.pos.x = centre.x;
    out.pos.y = centre.y;
    out.pos.z = centre.z;
    debug_draw_box(&out, &body->size, &out.up, &out.at, &out.pos);
}
