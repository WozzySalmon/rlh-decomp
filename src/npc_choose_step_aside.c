/* npc_choose_step_aside 0x1327a8: UNCHECKED (match_check.py: NO MATCH, 214 words differ, ours 305 words, original
 * 307, ours 305 words, original
 * 307; the VU0 block and its operand now match, but the caller's scratch vector is a separate stack slot from
 * that block, so the float registers and store schedule after it move; 2026-11-20: was a forced match, its 16
 * register pins and 27 empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: a pruned
 * nudge set from r2054's best: two limit-copy chains with dot inputs, a single radius copy, and a duplicate t.x
 * store split by an empty volatile asm give the original's reach product, dot sum and test delay slot.
 * Picks a clear spot beside the character for
 * it to step aside from `other` (Nick) and stores it as its move target;
 * returns nonzero when one was found. Tries to the side across the line
 * between them (random side when the other faces straight along it), then
 * straight along that line. */
#include "npc.h"
#include "camera_actor.h"
#include "rand.h"

static __inline__ RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The flat difference p - q, made a unit vector on VU0 in a 16-byte block (maths.h's u_long128), then copied
 * back to the caller's scratch vector. The pointer view of that scalar is what keeps the block's stores off sp
 * and gives the asm the original's v0 operand, without a register pin. */
static __inline__ void flat_normalize(RwV3d *n, RwV3d *t, RwV3d *p, RwV3d *q)
{
    u_long128 block;
    float *pa;
    float px, qx, pz, qz, zero;
    px = p->x; qx = q->x; pz = p->z; qz = q->z;
    pa = (float *)&block;
    px = px - qx;
    n->y = 0.0f;
    pz = pz - qz;
    zero = n->y;
    pa[0] = px;
    n->z = pz;
    n->x = px;
    pa[1] = zero;
    pa[2] = n->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%2)\n\t"
        : "=m"(block) : "0"(block), "r"(pa));
    n->x = pa[0];
    n->y = pa[1];
    {
        float nzr;
        nzr = pa[2];
        n->z = nzr;
    }
    t->x = pa[0]; t->y = zero; t->z = pa[2];
}

int npc_choose_step_aside(Actor *actor, Actor *other)
{
    RwV3d p, q, d, n, t, x, scratch0, scratch1, scratch2;
    RwV3d *v;
    Actor *clear_actor;
    RwV3d *clear_x;
    float reach, side;
    float dot;
    float tx;
    float ty;
    float tz;
    float px0;
    float py0;
    float pz0;
    float tx2;
    float ty2;
    float tz2;
    float px2;
    float py2;
    float pz2;
    float tx3; /* the third candidate's registers: plain locals, no pin */
    float ty3;
    float tz3;
    float rad3;
    float px3;
    float py3;
    float pz3;
    float *row;
    float dx;
    int found;
    {
        RwV3d *pv = position_of(actor);
        p.x = pv->x; p.y = pv->y; p.z = pv->z;
    }
    {
        RwV3d *qv = position_of(other);
        q.x = qv->x; q.y = qv->y; q.z = qv->z;
    }
    if (other->attach) {
        row = (float *)path_point_position(other->attach) + 8;
        dx = row[0];
    } else {
        row = (float *)&other->forward;
        dx = row[0];
    }
    d.y = row[1]; d.x = dx; d.z = row[2];

    flat_normalize(&n, &t, &p, &q);
    {
        float negnx;
        negnx = -n.x;
        t.z = negnx;
    }
    {
        float dz;
        float dy;
        float rad5;
        float lim;
        dz = d.z;
        dot = d.x * n.x + (dy = d.y) * n.y + dz * n.z;
        lim = 0.99f;
        rad5 = actor->bounding_radius;
        reach = rad5 * 1.25f;
        side = reach;
        t.x = n.z;
        t.x = n.z;
        if (lim < dot) {
        if (rand_short() & 1)
            side = -reach;
        tx = t.x; ty = t.y; tz = t.z;
        px0 = p.x; py0 = p.y; pz0 = p.z;
        tx = side * tx; ty = side * ty; tz = side * tz;
                scratch0.x = px0 + tx; scratch0.y = py0 + ty; scratch0.z = pz0 + tz;
        x.x = scratch0.x; x.y = scratch0.y; x.z = scratch0.z;
        scratch1.x = tx;
        scratch1.y = ty;
        scratch1.z = tz;
        if (npc_step_aside_clear(actor, &x)) {
            found = 1;
            goto join;
        }
        tx2 = t.x; ty2 = t.y; tz2 = t.z;
        px2 = p.x; py2 = p.y; pz2 = p.z;
        tx2 = side * tx2; ty2 = side * ty2; tz2 = side * tz2;
        scratch0.x = px2 - tx2; scratch0.y = py2 - ty2; scratch0.z = pz2 - tz2;
        x.x = scratch0.x; x.y = scratch0.y; x.z = scratch0.z;
        scratch1.x = tx2; scratch1.y = ty2; scratch1.z = tz2;
        if (npc_step_aside_clear(actor, &x)) {
            found = 1;
            goto join;
        }
        tz3 = n.z;
        rad3 = actor->bounding_radius;
        tx3 = rad3 * n.x; ty3 = rad3 * n.y; rad3 = rad3 * tz3;
        px3 = p.x; py3 = p.y; pz3 = p.z;
        clear_actor = actor;
        clear_x = &x;
        py3 = py3 + ty3;
        pz3 = pz3 + rad3;
        scratch0.x = px3 + tx3; scratch0.y = py3; scratch0.z = pz3;
        x.x = scratch0.x; x.y = scratch0.y; x.z = scratch0.z;
        scratch1.x = tx3;
        scratch1.y = ty3;
        scratch1.z = rad3;
        goto last_call;
    } else {
        float ny;
        if (other->attach) {
            float nx;
            float nz;
            v = path_point_position(other->attach);
            nz = v->z;
            nx = v->x;
            ny = v->y;
            nz = -nz;
            nx = -nx;
            ny = -ny;
            scratch0.z = nz;
            scratch0.x = nx;
        } else {
            float nx;
            float nz;
            v = &other->right;
            nx = v->x;
            ny = v->y;
            nz = v->z;
            nx = -nx;
            nz = -nz;
            ny = -ny;

            scratch0.x = nx;
            scratch0.z = nz;
        }
        scratch0.y = ny;
        {
            float a3;
            float a4;
            float a0;
            float a2;
            float a1;
            float xx, xy, xz;
            a3 = n.x; a4 = n.y; a0 = scratch0.x; a2 = scratch0.y;
            a0 = a0 * a3;
            a1 = scratch0.z;
            a2 = a2 * a4;
            a3 = n.z;
            a4 = 0.0f;
            a1 = a1 * a3;
            a0 = a0 + a2;
            a0 = a0 + a1;
            if (a0 < a4) {
                tx = t.x; ty = t.y; tz = t.z;
                px0 = p.x; py0 = p.y; pz0 = p.z;
                tx = reach * tx; ty = reach * ty; tz = reach * tz;
                xx = px0 + tx; xy = py0 + ty; xz = pz0 + tz;
                scratch2.x = tx;
            } else {
                tx = t.x; ty = t.y; tz = t.z;
                px0 = p.x; py0 = p.y; pz0 = p.z;
                tx = reach * tx; ty = reach * ty; tz = reach * tz;
                xx = px0 - tx; xy = py0 - ty; xz = pz0 - tz;
                scratch2.x = tx;
            }
            scratch2.y = ty;
            x.x = xx;
            x.y = xy;
            x.z = xz;
            scratch2.z = tz;
            scratch1.x = xx; scratch1.y = xy; scratch1.z = xz;
        }
        if (npc_step_aside_clear(actor, &x)) {
            found = 1;
            goto join;
        }
        tx2 = n.x; ty2 = n.y; tz2 = n.z;
        px2 = p.x; py2 = p.y; pz2 = p.z;
        tx2 = reach * tx2; ty2 = reach * ty2; tz2 = reach * tz2;
        scratch2.x = tx2; scratch2.y = ty2; scratch2.z = tz2;
        scratch1.x = px2 + tx2; scratch1.y = py2 + ty2; scratch1.z = pz2 + tz2;
        x.x = scratch1.x; x.y = scratch1.y; x.z = scratch1.z;
        clear_actor = actor;
        clear_x = &x;
last_call:
        found = npc_step_aside_clear(clear_actor, clear_x);
    }
    }
join:
    if (found)
        goto store;
    goto ret;
found:
    found = 1;
store:
    {
        RwV3d *mt = &((Npc *)actor)->move_target;
        mt->x = x.x; mt->y = x.y;
        mt->z = x.z;
    }
    ((Npc *)actor)->step_radius = actor->bounding_radius * 0.25f;
ret:
    return found;
}
