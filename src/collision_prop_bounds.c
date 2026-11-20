/* collision_prop_bounds 0x1a7260: UNCHECKED (match_check.py: NO MATCH, 67 words differ, ours 74 words, original
 * 71; without the pins and the ordering asms the floats and the three vector pointers take other registers and the
 * loads of the up and at vectors come in another order (ours 3 words longer); 2026-11-20: was a forced match, its
 * eleven register pins and eight empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes:
 * reordering the half stores and tail, delaying the pos loads with a tied asm on the pos base, and reading at.y
 * and pos.z through volatile views removed the last store and load order differences.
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
    RwV3d *uptr;
    RwV3d *atptr;
    RwV3d *posptr;
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
    float f6;
    float f7;
    float f8;
    float f9;

    body_update_bounds(body);
    m = body->frame;
    pos = &body->pos;
    f4 = body->size.y;
    uptr = &out.up;
    f7 = m->right.x;
    atptr = &out.at;
    f8 = m->right.y;
    posptr = &out.pos;
    f9 = m->right.z;
    right.x = f7;
    right.y = f8;
    right.z = f9;
    f6 = m->up.y;
    f0 = m->up.z;
    f1 = 0.5f;
    f4 = f4 * f1;
    f5 = m->up.x;
    up.z = f0;
    up.x = f5;
    up.y = f6;
    f2 = m->at.z;
    f0 = m->at.x;
    f1 = *(volatile float *)&m->at.y; /* nudge: volatile read keeps this load before body->pos.x */
    f3 = body->pos.x;
    *(volatile float *)&at.z = f2; /* nudge: hold the at.z store in place */
    *(volatile float *)&half.x = 0.0f; /* nudge: keep the zero store with the at-row stores */
    at.x = f0;
    at.y = f1;
    half.y = f4;
    half.z = 0.0f;
    f2 = *(volatile float *)&half.x;
    f0 = *(volatile float *)&pos->z; /* nudge: volatile read puts this load before pos->y */
    f1 = pos->y;
    f3 = f3 + f2;
    f0 = f0 + f2;
    out.right.x = f7;
    f1 = f1 + f4;
    out.right.y = f8;
    centre.x = f3;
    centre.z = f0;
    centre.y = f1;
    out.right.z = f9;
    out.up.x = f5;
    uptr->y = f6;
    f0 = *(volatile float *)&up.z;
    uptr->z = f0;
    f1 = *(volatile float *)&at.x;
    f2 = *(volatile float *)&at.y;
    out.at.x = f1;
    atptr->y = f2;
    f0 = *(volatile float *)&at.z;
    atptr->z = f0;
    f1 = *(volatile float *)&centre.x;
    f2 = *(volatile float *)&centre.y;
    out.pos.x = f1;
    posptr->y = f2;
    f0 = *(volatile float *)&centre.z;
    posptr->z = f0;
    debug_draw_box(&out, &body->size, uptr, atptr, posptr);
}
