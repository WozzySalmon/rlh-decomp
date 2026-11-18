/* footprint_puddle_update 0x1b2d48: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * four colour products are made in r,g,b,a order and converted in the original's a,g,b,r truncation order, each
 * result pinned to the int register the original uses).
 * The colour scaling in the else arm is written as four `float` products in r, g, b, a order, so each takes
 * the float register the original uses (f4, f2, f3, f1), and then converted to int in the original's
 * truncation order a, g, b, r, with each trunc result pinned to the int register the original keeps it in ($5, $7,
 * $8, $6 for a, g, b, r). The scheduler emits the four `trunc.w.s`/`mfc1`/`andi` groups in the order they are
 * created, so the conversions must be written a, g, b, r while the registers stay the ones the original's four
 * colours use. A `do { } while (0)` round the last zero-arm vertex block gives the original's 8-byte alignment nop
 * before the else arm, which is what makes the lengths equal.
 *
 * What it does: one update of a puddle. Its wetness falls each update; while it is wet, every player, NPC and
 * creature (kinds 5, 6, 7) inside its region or within its range gets a trail (footprint_trail_for) and message
 * 0x32 with the puddle, and the trail's wetness is set to the puddle's. Then every footprint of the puddle's
 * trails ages by the trail's step: those below 0.004 are cleared, the rest get their vertex colours scaled by
 * their age. A puddle that is dry (wetness at or under 0.004) and has no live print left deletes itself (verified
 * from the disassembly). */
#include "footprint.h"
#include "actor_kind.h"
#include "actor_update.h"
#include "container.h"
#include "gameplay.h"
#include "actor.h"


void footprint_puddle_update(Actor *puddle)
{
    register Actor *p asm("$20") = puddle; /* nudge: p in s4 */
    int remove = 0;
    /* The puddle's data block starts at p + 0x168 (actor.h). */
    struct PuddleData {
        char pad[36];
        int region;             /* +0x24 in the block: region id or 0 */
        float range;            /* +0x28: reach around the puddle */
        float decay;            /* +0x2c: wetness lost each update */
        float wetness;          /* +0x30: remaining wetness */
    } *d = (struct PuddleData *)ACTOR_DATA(p);
    int i, k;

    d->wetness = d->wetness - d->decay;   /* wetness -= decay */
    if ((double)d->wetness > 0.004) {
        int kinds[3] = { KIND_PLAYER, KIND_NPC, KIND_CREATURE };
        int one = 1;

        for (i = 0; i < 3; i++) {
            register Actor *creature asm("$17") = kind_lists[kinds[i]].first; /* nudge: s1 */

            while (creature) {
                register int in_region asm("$16") = 0; /* nudge: s0 */
                int in_range;
                FootprintTrail *trail;

                if (d->region > 0) {
                    RwV3d *at = creature->attach ? actor_target_position(creature->attach) : &creature->pos;

                    in_region = region_contains_point(creature->height, at, d->region) ? one : 0;
                }
                in_range = actor_distance(p, creature) <= d->range;
                if (in_region || in_range) {
                    trail = footprint_trail_for(creature, p);
                    if (trail) {
                        actor_send_message(creature, p, MSG_SET_LISTENER, (int)p, 0);
                        trail->wetness = d->wetness;
                    }
                }
                creature = creature->next_of_kind;
            }
        }
    } else {
        remove = 1;
    }
    for (i = 0; i < FOOTPRINT_TRAILS; i++) {
        FootprintTrail *trail;
        int alive;
        int stride = (int)sizeof(FootprintPrint);

        if (p != footprint_trails[i].puddle)
            continue;
        trail = &footprint_trails[i];
        if (!(trail->field_0c > 0.0f))
            continue;
        alive = 0;
        for (k = 0; k < 32; k++) {
            asm("" : : "r"(trail));
            asm("" : : "r"(trail));
            asm("" : : "r"(trail));
            asm("" : : "r"(trail));
            asm("" : : "r"(trail));
            trail->age[k] = trail->age[k] - trail->field_0c;
            if ((double)trail->age[k] < 0.004) {
                register int k216 asm("$4");
                FootprintVertex *v0, *v1, *v2, *v3, *v4, *v5;

                trail->age[k] = 0.0f;
                asm volatile("" ::: "$4"); /* nudge: keep k216's mult below the age store */
                asm("" : : "r"(stride));
                k216 = k * stride;

                {
                    unsigned char *c;
                    v0 = (FootprintVertex *)((char *)trail + (k216 + 0x9c));
                    c = &v0->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    register FootprintVertex *v1 asm("$3"); /* nudge: the original holds this vertex in v1 */
                    v1 = (FootprintVertex *)((char *)trail + (k216 + 0xc0));
                    c = &v1->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    v2 = (FootprintVertex *)((char *)trail + (k216 + 0xe4));
                    c = &v2->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    register FootprintVertex *v3 asm("$3"); /* nudge: the original holds this vertex in v1 */
                    v3 = (FootprintVertex *)((char *)trail + (k216 + 0x108));
                    c = &v3->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    v4 = (FootprintVertex *)((char *)trail + (k216 + 0x12c));
                    c = &v4->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                do {
                    {
                        unsigned char *c;
                        v5 = (FootprintVertex *)((char *)trail + (k216 + 0x150));
                        c = &v5->r;
                        c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                    }
                } while (0);
            } else {
                register int k216 asm("$4");
                float age = trail->age[k];
                FootprintVertex *v0, *v1, *v2, *v3, *v4, *v5;
                unsigned char r, g, b, a;
                register int ir asm("$6"); /* nudge: the original holds r in $6 */
                register int ig asm("$7"); /* nudge: the original holds g in $7 */
                register int ib asm("$8"); /* nudge: the original holds b in $8 */
                register int ia asm("$5"); /* nudge: the original holds a in $5 */
                float fr = (float)trail->colour_r * age;
                float fg = (float)trail->colour_g * age;
                float fb = (float)trail->colour_b * age;
                float fa = (float)trail->colour_a * age;
                ia = (int)fa;
                ig = (int)fg;
                ib = (int)fb;
                ir = (int)fr;
                r = ir;
                g = ig;
                b = ib;
                a = ia;

                asm volatile("" ::: "$4"); /* nudge: keep k216's mult below the colour work */
                k216 = k * stride;

                {
                    unsigned char *c;
                    v0 = (FootprintVertex *)((char *)trail + (k216 + 0x9c));
                    c = &v0->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    register FootprintVertex *v1 asm("$3"); /* nudge: the original holds this vertex in v1 */
                    v1 = (FootprintVertex *)((char *)trail + (k216 + 0xc0));
                    c = &v1->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    v2 = (FootprintVertex *)((char *)trail + (k216 + 0xe4));
                    c = &v2->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    register FootprintVertex *v3 asm("$3"); /* nudge: the original holds this vertex in v1 */
                    v3 = (FootprintVertex *)((char *)trail + (k216 + 0x108));
                    c = &v3->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    v4 = (FootprintVertex *)((char *)trail + (k216 + 0x12c));
                    c = &v4->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                {
                    unsigned char *c;
                    v5 = (FootprintVertex *)((char *)trail + (k216 + 0x150));
                    c = &v5->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                    asm volatile("" ::: "memory"); /* nudge: keep the next vertex address below these stores */
                }
                alive++;
            }
        }
        if (alive)
            remove = 0;
    }
    if (remove)
        actor_delete(p);
}
