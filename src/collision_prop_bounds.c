/* collision_prop_bounds 0x1a7260: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 *
 * Debug draw: refreshes the body's bounds, copies its frame's right, up and at rows through temporaries (0x10
 * apart on the stack), puts the body's position plus (0, size.y / 2, 0) as the centre row, and draws the oriented
 * box (debug_draw_box) with the body's size (+0x70) (verified: the words; the argument roles are inferred). */
#include "collision.h"
#include "system.h"

void collision_prop_bounds(Body *body)
{
    RwMatrix out;
    RwV3d right, up, at, centre, half;
    RwMatrix *m;
    RwV3d *p_up;
    RwV3d *p_at;
    RwV3d *p_pos;

    body_update_bounds(body);
    m = body->frame;
    /* nudge: row pointers keep the writes to out.up, out.at and out.pos through a2, a3 and t0 */
    p_up = &out.up;
    p_at = &out.at;
    p_pos = &out.pos;
    set_vec3(&right, m->right.x, m->right.y, m->right.z);
    set_vec3(&up, m->up.x, m->up.y, m->up.z);
    set_vec3(&at, m->at.x, m->at.y, m->at.z);
    set_vec3(&half, 0.0f, body->size.y * 0.5f, 0.0f);
    add_vec3(&centre, &body->pos, &half);
    copy_vec3(&out.right, &right);
    copy_vec3(p_up, &up);
    copy_vec3(p_at, &at);
    copy_vec3(p_pos, &centre);
    debug_draw_box(&out, &body->size);
}
