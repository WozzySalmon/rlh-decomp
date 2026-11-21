/* collision_prop_bounds 0x1a7260: UNCHECKED (match_check.py: NO MATCH, 62 words differ, ours 64 words, original
 * 71; the original keeps the frame's right row in f7-f9 and reloads the up, at and centre rows from the stack
 * copy, and its three row pointers are a2, a3 and t0).
 *
 * Debug draw: refreshes the body's bounds, copies its frame's right, up and at rows through temporaries (0x10 apart
 * on the stack), puts the body's position plus (0, size.y / 2, 0) as the centre row, and draws the oriented box
 * (debug_draw_box) with the body's size (+0x70) (verified: the words; the argument roles are inferred).
 *
 * Plain C: writing the rows straight to the stack temporaries and then to the matrix, with the half vector before
 * the at and up rows, keeps the frame-sourced block at 64(sp) and the matrix copy at 0(sp) without pins or asms. */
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
    half.x = 0.0f;
    half.y = body->size.y * 0.5f;
    half.z = 0.0f;
    at.x = m->at.x;
    at.y = m->at.y;
    at.z = m->at.z;
    up.x = m->up.x;
    up.y = m->up.y;
    up.z = m->up.z;
    centre.x = body->pos.x + half.x;
    centre.y = pos->y + half.y;
    centre.z = pos->z + half.z;
    out.right.x = right.x;
    out.right.y = right.y;
    out.right.z = right.z;
    out.up.x = up.x;
    out.up.y = up.y;
    out.up.z = up.z;
    out.pos.x = centre.x;
    out.pos.y = centre.y;
    out.pos.z = centre.z;
    out.at.x = at.x;
    out.at.y = at.y;
    out.at.z = at.z;
    debug_draw_box(&out, &body->size, &out.up, &out.at, &out.pos);
}
