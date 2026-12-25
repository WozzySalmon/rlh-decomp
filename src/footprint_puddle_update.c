/* footprint_puddle_update 0x1b2d48: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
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

/* nudge: RenderWare's RwIm3DVertexSetRGBA macro shape (do-while(0) with a
 * colour pointer) keeps the per-vertex address and byte-store schedule. */
#define SET_RGBA(vert, _r, _g, _b, _a) do { \
    FootprintVertex *_v = (vert); \
    unsigned char *_c = &_v->r; \
    _v->r = (_r); \
    _c[1] = (_g); \
    _c[2] = (_b); \
    _c[3] = (_a); \
} while (0)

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
    FootprintTrail *trail;

    d->wetness = d->wetness - d->decay;   /* wetness -= decay */
    if ((double)d->wetness > 0.004) {
        int kinds[3] = { KIND_PLAYER, KIND_NPC, KIND_CREATURE };

        for (i = 0; i < 3; i++) {
            Actor *creature = kind_lists[kinds[i]].first;

            while (creature) {
                int in_region = 0;
                int in_range;

                if (d->region > 0) {
                    RwV3d *at = creature->attach ? actor_target_position(creature->attach) : &creature->pos;

                    if (region_contains_point(at, creature->height, d->region))
                        in_region = 1;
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
        int alive;

        if (p != footprint_trails[t].puddle)
            continue;
        trail = &footprint_trails[t];
        if (!(trail->fade_rate > 0.0f))
            continue;
        alive = 0;
        for (k = 0; k < 32; k++) {
            trail->age[k] = trail->age[k] - trail->fade_rate;
            if ((double)trail->age[k] < 0.004) {
                trail->age[k] = 0.0f;
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 0], 0, 0, 0, 0);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 1], 0, 0, 0, 0);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 2], 0, 0, 0, 0);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 3], 0, 0, 0, 0);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 4], 0, 0, 0, 0);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 5], 0, 0, 0, 0);
            } else {
                float age = trail->age[k];
                unsigned char r = (int)(trail->colour_r * age);
                unsigned char g = (int)(trail->colour_g * age);
                unsigned char b = (int)(trail->colour_b * age);
                unsigned char a = (int)(trail->colour_a * age);

                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 0], r, g, b, a);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 1], r, g, b, a);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 2], r, g, b, a);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 3], r, g, b, a);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 4], r, g, b, a);
                SET_RGBA(&((FootprintVertex *)trail->prints)[k * 6 + 5], r, g, b, a);
                alive++;
            }
        }
        if (alive)
            remove = 0;
    }
    if (remove)
        actor_delete(p);
}
