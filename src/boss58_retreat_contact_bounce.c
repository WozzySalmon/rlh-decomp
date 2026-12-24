/* boss58_retreat_contact_bounce 0x109790: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since
 * the VU0 length's aligned block shares its stack slot with the forward-axis copy and is filled in place).
 * The three matrix rows are copied by a file-local v3_set inline on the fields' own addresses, creature_jump_land's
 * helper: lwc1/swc1 per component, the first store folded off the actor base (verified: the words).
 * Boss 0x58's contact callback while it retreats (installed at Actor.on_contact by boss58_enter_retreat): when
 * `other` is within its body radius + 0.5 of the boss on the ground plane, turns the boss to its forward axis
 * reflected off the line between them (the boss's three axis rows are rebuilt from that heading) and sets its
 * body's goal to a point 2 x (radius + 0.5) from the other along that heading, with the slide direction the line
 * and the slide count 10, then flag 0x2000000 (verified: the arithmetic and stores; roles inferred from the port's
 * note). */
#include "maths.h"
#include "creature_update.h"
#include "body.h"

/* d = *s, one component at a time: the original's copies of a matrix row are lwc1/swc1 pairs, not a struct move
 * (inferred: the words; the same helper as creature_jump_land's, whose row copies these are word for word). */
static __inline__ void v3_set(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void boss58_retreat_contact_bounce(Creature *boss, Actor *other)
{
    RwV3d boss_pos;
    RwV3d other_pos;
    RwV3d line;
    RwV3d *p;
    RwV3d *fwd;
    RwV3d *bpos;
    RwV3d *bslide;
    Body *body;
    float radius;
    float length;
    float reach;
    /* The VU0 length's aligned block shares its stack slot with the forward-axis copy, as in the original
     * (verified: both at sp+48). */
    union { u_long128 b; RwV3d v; } blk;

    p = boss->attach ? actor_target_position(boss->attach) : &boss->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    p = other->attach ? actor_target_position(other->attach) : &other->pos;
    other_pos.x = p->x; other_pos.y = p->y; other_pos.z = p->z;
    radius = body_radius(other) + 0.5f;
    line.y = 0.0f;
    line.x = other_pos.x - boss_pos.x;
    line.z = other_pos.z - boss_pos.z;
    /* The length on VU0. The asm writes v0 without naming it a clobber: the block's pointer is in v0, as in the
     * original, and nothing reads v0 across the asm (verified: the words match). */
    {
        float *pa = (float *)&blk;

        pa[0] = line.x; pa[1] = line.y; pa[2] = line.z;
        __asm__ __volatile__(
            "lqc2 $vf5, 0(%1)\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 $2, $vi22\n\t"
            "mtc1 $2, %0"
            : "=f"(length) : "r"(pa) : "memory");
    }
    if (length < radius) {
        RwV3d out;
        RwV3d in;
        RwV3d n;
        RwMatrix m;

        line.x = line.x / length;
        line.y = line.y / length;
        line.z = line.z / length;
        if (boss->attach) {
            fwd = &((Actor *)boss)->forward;
            p = (RwV3d *)((char *)path_point_position(boss->attach) + 32);
            blk.v.x = p->x; blk.v.y = p->y; blk.v.z = p->z;
        } else {
            fwd = &((Actor *)boss)->forward;
            blk.v.x = fwd->x; blk.v.y = fwd->y; blk.v.z = fwd->z;
        }
        in.x = line.x; in.y = line.y; in.z = line.z;
        n.x = blk.v.x; n.y = blk.v.y; n.z = blk.v.z;
        vec3_reflect(&out, &in, &n);
        matrix_from_direction(&m, &out);
        v3_set(&((Actor *)boss)->right, &m.right);
        v3_set(&((Actor *)boss)->up, &m.up);
        ((Actor *)boss)->forward.x = m.at.x;
        body = (Body *)((Actor *)boss)->body;
        bslide = &body->slide;
        bpos = &body->pos;
        fwd->y = m.at.y;
        fwd->z = m.at.z;
        reach = radius + radius;
        n.x = reach * out.x;
        n.y = reach * out.y;
        n.z = reach * out.z;
        in.x = other_pos.x + n.x;
        in.y = other_pos.y + n.y;
        in.z = other_pos.z + n.z;
        in.y = body->pos.y;
        bpos->x = in.x; bpos->y = in.y; bpos->z = in.z;
        body->slide_count = 10;
        boss->flags |= 0x2000000;
        bslide->x = line.x; bslide->y = line.y; bslide->z = line.z;
    }
}
