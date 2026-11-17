/* collision_prop_bounds 0x1a7260: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since
 * reordering the half stores and tail, delaying the pos loads with a tied asm on the pos base, and reading at.y
 * and pos.z through volatile views removed the last store and load order differences).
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
    register RwV3d *uptr asm("$6"), *atptr asm("$7"), *posptr asm("$8"); /* nudge: call row bases in a2-a3/t0 */
    register float f0 asm("$f0"), f1 asm("$f1"), f2 asm("$f2"), f3 asm("$f3"), f4 asm("$f4");
    register float f5 asm("$f5"), f6 asm("$f6"), f7 asm("$f7"), f8 asm("$f8"), f9 asm("$f9");

    body_update_bounds(body);
    m = body->frame;
    pos = &body->pos;
    f4 = body->size.y;
    uptr = &out.up; asm volatile("" : "=r"(uptr) : "0"(uptr)); /* nudge: hold the base here */
    f7 = m->right.x;
    atptr = &out.at; asm volatile("" : "=r"(atptr) : "0"(atptr));
    f8 = m->right.y;
    posptr = &out.pos; asm volatile("" : "=r"(posptr) : "0"(posptr));
    f9 = m->right.z;
    asm volatile("" : : "r"(&body->size));
    asm volatile("" : : "r"(&out));
    right.x = f7;
    right.y = f8;
    right.z = f9;
    f6 = m->up.y;
    asm("" : "=f"(f6) : "0"(f6)); /* nudge: up.y load before up.z */
    f0 = m->up.z;
    f1 = 0.5f;
    f4 = f4 * f1;
    f5 = m->up.x;
    asm("" : "=f"(f5) : "0"(f5), "f"(f4)); /* nudge: up.x load after the half-size multiply */
    up.z = f0;
    up.x = f5;
    up.y = f6;
    f2 = m->at.z;
    f0 = m->at.x;
    asm("" : "=f"(f0) : "0"(f0), "f"(f2)); /* nudge: at.x after at.z */
    f1 = *(volatile float *)&m->at.y; /* nudge: volatile read keeps this load before body->pos.x */
    asm("" : "=f"(f1) : "0"(f1), "f"(f0), "f"(f2)); /* nudge: at.y load ordering */
    asm("" : "=f"(f1) : "0"(f1), "f"(f0)); /* nudge: at.y after at.x */
    f3 = body->pos.x;
    *(volatile float *)&at.z = f2; /* nudge: hold the at.z store in place */
    *(volatile float *)&half.x = 0.0f; /* nudge: keep the zero store with the at-row stores */
    at.x = f0;
    at.y = f1;
    half.y = f4;
    half.z = 0.0f;
    f2 = *(volatile float *)&half.x;
    asm("" : "=r"(pos) : "0"(pos), "f"(f3)); /* nudge: delay pos loads */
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
