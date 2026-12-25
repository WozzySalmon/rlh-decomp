/* broken_door_update 0x1e8260: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Per-frame update of a broken-door actor (verified: disassembly; roles inferred). Before it breaks: deletes the actor
 * when its door actor is missing; once the trigger is set or someone is within the radius of the door's position,
 * sets state 1 and makes the loose panel. After: counts the delay down by 1/30 and, when it reaches 0, makes a dent
 * of a random depth (broken_door_dent), up to max_dents of them, with a new random delay each; then sets finished. */
#include "broken_door.h"
#include "attach.h"
#include "trigger.h"

void broken_door_update(Actor *actor)
{
    BrokenDoorData *d = BROKEN_DOOR_DATA(actor);
    Actor *door;
    RwV3d *p;
    RwV3d pos, centre;
    float depth;

    if (d->state == 0) {
        door = actor_by_decl_index(d->door_decl);
        if (door == 0) {
            actor_delete(actor);
            return;
        }
        if (door->attach)
            p = actor_target_position(door->attach);
        else
            p = &door->pos;
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
        if (trigger_get(d->trigger) == 0) {
            centre.x = pos.x;
            centre.y = pos.y;
            centre.z = pos.z;
            if (broken_door_someone_near(d->radius, actor, &centre) == 0)
                return;
        }
        d->state = 1;
        broken_door_make_panel(actor, door);
    } else if (d->finished == 0) {
        d->delay -= 0.033333335f;
        if (d->delay <= 0.0f) {
            if (d->dent_count < d->max_dents) {
                depth = d->depth * (__builtin_fabsf(rand_bell()) + 0.5f);
                if (d->reverse)
                    depth = -depth;
                broken_door_dent(actor, depth);
                d->dent_count++;
                d->delay = rand_float_range(d->delay_min, d->delay_max);
            } else {
                d->finished = 1;
            }
        }
    }
}
