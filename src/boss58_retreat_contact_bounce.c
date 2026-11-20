/* boss58_retreat_contact_bounce 0x109790: UNCHECKED (match_check.py: NO MATCH, 143 words differ, ours 181 words,
 * original 182; without them the registers and the order of the loads and stores differ from +0x90 on (not looked
 * into further: a large difference, left for the matching pass); 2026-11-20: was a forced match, its register pin
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the three matrix rows are copied by a
 * file-local v3_set inline on the fields' own addresses, creature_jump_land's helper: lwc1/swc1 per component, the
 * first store folded off the actor base. That lets the scheduler interleave the body load, the two constants and
 * the bpos/bslide bases between the right row's stores as the original does, where the plain per-field assignments
 * hoisted m.at.y and delayed m.right.z. No float or pointer pin is needed in the tail; the only nudge is
 * retreat_length's v0 pin, which the VU0 copy needs.
 * Boss 0x58's contact callback while it retreats (installed at Actor.field_c4 by boss58_enter_retreat): when
 * `other` is within its body radius + 0.5 of the boss on the ground plane, turns the boss to its forward axis
 * reflected off the line between them (the boss's three axis rows are rebuilt from that heading) and sets its
 * body's goal to a point 2 x (radius + 0.5) from the other along that heading, with the slide direction the line
 * and the slide count 10, then flag 0x2000000 (verified: the arithmetic and stores; roles inferred from the port's
 * note). */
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

/* The VU0 length as this file inlines it: the vector is copied into an aligned float[4] through a pointer pinned
 * to v0, as the original does (verified: the original's lqc2/vmul/vaddy/vaddz/vsqrt/cfc2 v0 block, r512). */
static __inline__ float retreat_length(RwV3d *w)
{
    float t[4] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = t;
    pa[0] = w->x; pa[1] = w->y; pa[2] = w->z;   /* t[3] is never written */
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa) : "$2", "memory");
    return r;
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

    p = boss->attach ? actor_target_position(boss->attach) : &boss->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    p = other->attach ? actor_target_position(other->attach) : &other->pos;
    other_pos.x = p->x; other_pos.y = p->y; other_pos.z = p->z;
    radius = body_radius(other) + 0.5f;
    line.y = 0.0f;
    line.x = other_pos.x - boss_pos.x;
    line.z = other_pos.z - boss_pos.z;
    length = retreat_length(&line);
    if (length < radius) {
        RwV3d forward;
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
            forward.x = p->x; forward.y = p->y; forward.z = p->z;
        } else {
            fwd = &((Actor *)boss)->forward;
            forward.x = fwd->x; forward.y = fwd->y; forward.z = fwd->z;
        }
        in.x = line.x; in.y = line.y; in.z = line.z;
        n.x = forward.x; n.y = forward.y; n.z = forward.z;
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
