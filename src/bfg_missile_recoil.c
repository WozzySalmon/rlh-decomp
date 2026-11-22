/* bfg_missile_recoil 0x106720: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * BFG state 3 (missile recoil). While clip 0x99 plays: at the clip's event frame it sets the overcharge-effect
 * handle (+0x98) and the burst (+0x94) to -1 (one store: the original jumps to the tail's store of the value -1);
 * before it (frame below the event frame) it emits a missile-exhaust trail from model frame 4: the unit forward
 * axis (the attach point's, else the actor's) scaled by -4 / 2 is the direction, two colours from 0x40f550 and
 * 0x40f558 set the particle colour range, and particle_missile_exhaust adds 4 particles (cone 15, life 2, size
 * 0.1, rate 0.5) into the burst kept at +0x94. Any other clip, or the clip done, returns to state 0 (verified:
 * disassembly; roles inferred). */
#include "bfg.h"
#include "gameplay.h"
#include "ammo.h"
#include "attach.h"
#include "maths.h"

static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void bfg_missile_recoil(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos;
    BfgColour colour_a, colour_b;
    RwV3d direction;
    float unit[4] __attribute__((aligned(16)));
    void *frame;
    int current;

    if (actor->anim->clip != 153 || actor_clip_done(actor)) {
        ACTOR_STATE(actor) = 0;
    } else {
        current = actor_clip_frame(actor);
        if (current == actor->anim->record->event_frame) {
            d->spark_effect = -1;
            d->overcharge_effect = -1;
        } else if (current < (int)actor->anim->record->event_frame) {
            frame = anim_find_frame_by_id(actor->anim, 4);
            if (frame) {
                float two = 2.0f;
                float scale;
                float *p;
                frame_world_position(frame, &pos);
                colour_a = bfg_exhaust_colour_a;
                colour_b = bfg_exhaust_colour_b;
                if (actor->attach)
                    v3_copy(&direction, (RwV3d *)((char *)path_point_position(actor->attach) + 0x20));
                else
                    v3_copy(&direction, &actor->forward);
                p = unit;
                v3_copy((RwV3d *)p, &direction);
                VU0_NORMALIZE_AT(p);
                v3_copy(&direction, (RwV3d *)p);
                scale = -4.0f / two;
                direction.x = direction.x * scale;
                direction.y = direction.y * scale;
                direction.z = direction.z * scale;
                particle_set_colour_range(colour_a.rgba, colour_b.rgba);
                d->spark_effect = particle_missile_exhaust(15.0f, 2.0f, 0.1f, 0.5f, &pos, &direction,
                                                           4, d->spark_effect);
            }
        }
    }
}
