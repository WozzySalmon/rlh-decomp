/* footprint_puddle_update 0x1b2d48: one update of a puddle. Its wetness falls each update; while it is wet, every
 * player, NPC and creature (kinds 5, 6, 7) inside its region or within its range gets a trail
 * (footprint_trail_for) and message 0x32 with the puddle, and the trail's wetness is set to the puddle's. Then
 * every footprint of the puddle's trails ages by the trail's step: those below 0.004 are cleared, the rest get
 * their vertex colours scaled by their age. A puddle that is dry (wetness at or under 0.004) and has no live print
 * left deletes itself (verified from the disassembly). */
#include "footprint.h"
#include "actor_kind.h"
#include "actor_update.h"
#include "container.h"
#include "gameplay.h"
#include "actor.h"


void footprint_puddle_update(Actor *puddle)
{
    int remove = 0;
    int kinds[3] = { KIND_PLAYER, KIND_NPC, KIND_CREATURE };
    int i, k, j;

    PUDDLE_WETNESS(puddle) = PUDDLE_WETNESS(puddle) - PUDDLE_DECAY(puddle);
    if ((double)PUDDLE_WETNESS(puddle) > 0.004) {
        for (i = 0; i < 3; i++) {
            Actor *creature = kind_lists[kinds[i]].first;

            while (creature) {
                int in_region = 0;
                int in_range;
                FootprintTrail *trail;

                if (PUDDLE_REGION(puddle) > 0) {
                    RwV3d *at = creature->attach ? actor_target_position(creature->attach) : &creature->pos;

                    in_region = region_contains_point(creature->height, at, PUDDLE_REGION(puddle)) ? 1 : 0;
                }
                in_range = actor_distance(puddle, creature) <= PUDDLE_RANGE(puddle);
                if (in_region || in_range) {
                    trail = footprint_trail_for(creature, puddle);
                    if (trail) {
                        actor_send_message(creature, puddle, MSG_SET_LISTENER, (int)puddle, 0);
                        trail->wetness = PUDDLE_WETNESS(puddle);
                    }
                }
                creature = creature->next_of_kind;
            }
        }
    } else {
        remove = 1;
    }
    for (i = 0; i < FOOTPRINT_TRAILS; i++) {
        FootprintTrail *trail = &footprint_trails[i];
        int alive = 0;

        if (trail->puddle != puddle || !(trail->field_0c > 0.0f))
            continue;
        for (k = 0; k < 32; k++) {
            trail->age[k] = trail->age[k] - trail->field_0c;
            if ((double)trail->age[k] < 0.004) {
                trail->age[k] = 0.0f;
                for (j = 0; j < 6; j++) {
                    FootprintVertex *v = &trail->prints[k].vertex[j];

                    v->r = 0; v->g = 0; v->b = 0; v->a = 0;
                }
            } else {
                float age = trail->age[k];
                unsigned char r = (int)((float)trail->colour_r * age);
                unsigned char g = (int)((float)trail->colour_g * age);
                unsigned char b = (int)((float)trail->colour_b * age);
                unsigned char a = (int)((float)trail->colour_a * age);

                for (j = 0; j < 6; j++) {
                    FootprintVertex *v = &trail->prints[k].vertex[j];

                    v->r = r; v->g = g; v->b = b; v->a = a;
                }
                alive++;
            }
        }
        if (alive)
            remove = 0;
    }
    if (remove)
        actor_delete(puddle);
}
