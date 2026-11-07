/* creature_dead_fade_step 0x11d040: one step of a dead creature's fade
 * (record in Creature.partner): advances its progress by its rate, sets the
 * position to the attach / own position with Y set to the record's base Y
 * lowered by progress times depth, and at 1.0 clears the record's active word and flag 0x1000000 and
 * stops its sound. */
#include "creature.h"

void creature_dead_fade_step(Creature *creature)
{
    DeadFade *fade = (DeadFade *)creature->partner;
    RwV3d *p, at;

    if (!fade)
        return;
    fade->progress += fade->rate;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    at.x = p->x;
    at.y = p->y;
    at.z = p->z;
    creature->flags |= 0x2000000;
    creature->pos.x = at.x;
    at.y = fade->base_y - fade->progress * fade->depth;
    creature->pos.y = at.y;
    creature->pos.z = at.z;
    if (fade->progress >= 1.0f) {
        fade->active = 0;
        creature->flags &= 0xfeffffff;
        if (fade->sound) {
            actor_sound_stop(fade->sound, 0.0f);
            fade->sound = 0;
        }
    }
}
