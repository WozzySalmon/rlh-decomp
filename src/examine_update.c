/* examine_update 0x101b48: UNCHECKED (match_check.py: NO MATCH, 142 words differ, ours 196 words, original 199;
 * the first actor's position pointer is read through other registers where the original copies it to a0 first, and
 * the floats and stack slots after it move (the pattern of npc_distance_at_least); 2026-11-20: was a forced match,
 * its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the nearness test and the
 * region flash were inlined functions of their own (their locals reuse stack slots 0, 16 and 32), each copying its
 * two points element-wise from a separate pointer, and the VU0 distance keeps its vector in a float[8] reached
 * through a pinned v0.
 * The shared script entity update, then: with both its actors set, tells the "near"
 * actor (message 0x42, with the sent actor or none) when the watched actor enters or leaves its range (armed,
 * flags allowing); with a region set and armed and flags allowing, flashes the light while the player (or the
 * near actor) is in the region. */
#include "container.h"
#include "maths.h"
#include "burst.h"

/* The VU0 distance as this file inlines it (verified: the words are the original's): one 16-byte-aligned
 * float[8], the operands copied into it through a pinned pointer, so the caller's position copies are read back
 * out of their stack slots instead of forwarded, and the stores base off the first vector's address (4(v0),
 * 16(v0), 20(v0), 24(v0)); the root's bits through v0 and the operands' addresses in registers. */
static __inline__ float examine_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

/* The nearness distance of the two actors (inferred: the original's stack slots 0, 16 and 32 for its two
 * points and the vector show this test as a function of its own, inlined, not locals of examine_update). */
static __inline__ float examine_near_distance(Actor *actor, Actor *near_actor)
{
    RwV3d a, b;
    RwV3d *p, *q;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    a.x = p->x; a.y = p->y; a.z = p->z;
    q = near_actor->attach ? actor_target_position(near_actor->attach) : &near_actor->pos;
    b.x = q->x; b.y = q->y; b.z = q->z;
    return examine_distance(&a, &b);
}

/* The region test and flash (inferred: its locals sit at the same 0, 16 and 32 as examine_near_distance's, so
 * it too was a function of its own, inlined). */
static __inline__ void examine_flash(Actor *actor, ExamineData *d, Actor *who)
{
    RwV3d position;
    unsigned char colour[4];
    RwV3d flash_at;
    RwV3d *p, *q;

    p = who->attach ? actor_target_position(who->attach) : &who->pos;
    position.x = p->x; position.y = p->y; position.z = p->z;
    if (!region_contains_point(who->height + who->field_124, &position, d->region))
        return;
    q = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    position.x = q->x; position.y = q->y; position.z = q->z;
    colour[2] = ((unsigned int)d->flash_colour & 0xff) >> 1;
    colour[1] = ((unsigned int)d->flash_colour & 0xff00) >> 9;
    colour[0] = ((unsigned int)d->flash_colour >> 17) & 0x7f;
    colour[3] = 0xff;
    flash_at.x = position.x; flash_at.y = position.y; flash_at.z = position.z;
    flash_add(0.25f, actor, &flash_at, colour);
}

void examine_update(Actor *actor)
{
    ExamineData *d = EXAMINE_DATA(actor);
    Actor *sent, *near_actor, *who;
    int inside;

    scriptent_update_common(actor);
    if (d->near_decl != -1 && d->sent_decl != -1) {
        inside = 0;
        sent = actor_by_decl_index(d->sent_decl);
        near_actor = actor_by_decl_index(d->near_decl);
        if (trigger_get(d->flag_a) && trigger_get(d->flag_b) && !trigger_get(d->flag_blocked)
            && d->armed && sent) {
            if (d->range == 0.0f)
                inside = 1;
            else
                inside = examine_near_distance(actor, near_actor) <= d->range;
        }
        if (inside == d->near_told)
            return;
        d->near_told = inside;
        actor_send_message(near_actor, 0, MSG_LOOK_AT, inside ? (int)sent : 0, 0);
        return;
    }
    if (d->region <= 0)
        return;
    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
        return;
    if (!d->armed)
        return;
    who = actor_by_decl_index(d->near_decl);
    if (!who)
        who = controlled_actor;
    examine_flash(actor, d, who);
}
