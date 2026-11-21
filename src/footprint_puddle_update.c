/* footprint_puddle_update 0x1b2d48: UNCHECKED (match_check.py: NO MATCH, 143 words differ, ours 292 words,
 * original 292; the creature walker and in_region hold swapped saved registers after the first loop, and the
 * per-vertex stores are scheduled in a different order). Splitting the trail loop's counter from the kinds loop's
 * counter gives the original's prologue and its s4, s2, s3 register map.
 * The colour scaling in the else arm is written as four `float` products in r, g, b, a order, then converted to
 * int in the original's truncation order a, g, b, r. The scheduler emits the four `trunc.w.s`/`mfc1`/`andi`
 * groups in the order they are created.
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
    Actor *p = puddle;
    int remove = 0;
    /* The puddle's data block starts at p + 0x168 (actor.h). */
    struct PuddleData {
        char pad[36];
        int region;             /* +0x24 in the block: region id or 0 */
        float range;            /* +0x28: reach around the puddle */
        float decay;            /* +0x2c: wetness lost each update */
        float wetness;          /* +0x30: remaining wetness */
    } *d = (struct PuddleData *)ACTOR_DATA(p);
    int i, t, k;

    d->wetness = d->wetness - d->decay;   /* wetness -= decay */
    if ((double)d->wetness > 0.004) {
        int kinds[3] = { KIND_PLAYER, KIND_NPC, KIND_CREATURE };
        int one = 1;

        for (i = 0; i < 3; i++) {
            Actor *creature = kind_lists[kinds[i]].first;

            while (creature) {
                int in_region = 0;
                int in_range;
                FootprintTrail *trail;

                if (d->region > 0) {
                    RwV3d *at = creature->attach ? actor_target_position(creature->attach) : &creature->pos;

                    in_region = region_contains_point(at, creature->height, d->region) ? one : 0;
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
    for (t = 0; t < FOOTPRINT_TRAILS; t++) {
        FootprintTrail *trail;
        int alive;
        int stride = (int)sizeof(FootprintPrint);

        if (p != footprint_trails[t].puddle)
            continue;
        trail = &footprint_trails[t];
        if (!(trail->field_0c > 0.0f))
            continue;
        alive = 0;
        for (k = 0; k < 32; k++) {
            trail->age[k] = trail->age[k] - trail->field_0c;
            if ((double)trail->age[k] < 0.004) {
                int k216;
                FootprintVertex *v0, *v2, *v4, *v5;

                trail->age[k] = 0.0f;
                k216 = k * stride;

                {
                    unsigned char *c;
                    v0 = (FootprintVertex *)((char *)trail + (k216 + 0x9c));
                    c = &v0->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                }
                {
                    unsigned char *c;
                    FootprintVertex *v1;
                    v1 = (FootprintVertex *)((char *)trail + (k216 + 0xc0));
                    c = &v1->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                }
                {
                    unsigned char *c;
                    v2 = (FootprintVertex *)((char *)trail + (k216 + 0xe4));
                    c = &v2->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                }
                {
                    unsigned char *c;
                    FootprintVertex *v3;
                    v3 = (FootprintVertex *)((char *)trail + (k216 + 0x108));
                    c = &v3->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
                }
                {
                    unsigned char *c;
                    v4 = (FootprintVertex *)((char *)trail + (k216 + 0x12c));
                    c = &v4->r;
                    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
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
                int k216;
                float age = trail->age[k];
                FootprintVertex *v0, *v2, *v4, *v5;
                unsigned char r, g, b, a;
                int ir;
                int ig;
                int ib;
                int ia;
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

                k216 = k * stride;

                {
                    unsigned char *c;
                    v0 = (FootprintVertex *)((char *)trail + (k216 + 0x9c));
                    c = &v0->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                }
                {
                    unsigned char *c;
                    FootprintVertex *v1;
                    v1 = (FootprintVertex *)((char *)trail + (k216 + 0xc0));
                    c = &v1->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                }
                {
                    unsigned char *c;
                    v2 = (FootprintVertex *)((char *)trail + (k216 + 0xe4));
                    c = &v2->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                }
                {
                    unsigned char *c;
                    FootprintVertex *v3;
                    v3 = (FootprintVertex *)((char *)trail + (k216 + 0x108));
                    c = &v3->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                }
                {
                    unsigned char *c;
                    v4 = (FootprintVertex *)((char *)trail + (k216 + 0x12c));
                    c = &v4->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
                }
                {
                    unsigned char *c;
                    v5 = (FootprintVertex *)((char *)trail + (k216 + 0x150));
                    c = &v5->r;
                    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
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
