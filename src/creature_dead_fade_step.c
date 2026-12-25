/* creature_dead_fade_step 0x11d040: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the
 * pointer's two-arm assignment and four short-lived float locals give the original's registers).
 * One step of a dead creature's fade
 * (record in Creature.state_data): advances its progress by its rate, sets the
 * position to the attach / own position with Y set to the record's base Y
 * lowered by progress times depth, and at 1.0 clears the record's active word and flag 0x1000000 and
 * stops its sound. */
#include "creature.h"

void creature_dead_fade_step(Creature *creature)
{
    DeadFade *fade = (DeadFade *)creature->state_data;
    RwV3d *p;
    RwV3d *pos;
    unsigned int flags;
    float x;
    RwV3d at;
    float z;
    float yv;
    float prog;
    float zr;

    if (!fade)
        return;
    fade->progress += fade->rate;
    if (creature->attach) {
        p = actor_target_position(creature->attach);
        pos = &creature->pos;
    } else {
        pos = &creature->pos;
        p = pos;
    }
    x = p->x;
    at.x = x;
    at.y = p->y;
    z = p->z;
    at.z = z;
    flags = creature->flags | 0x2000000;
    creature->flags = flags;
    prog = fade->progress;
    yv = fade->base_y - prog * fade->depth;
    at.y = yv;
    creature->pos.x = x;
    pos->y = at.y;
    zr = at.z;
    pos->z = zr;

    if (fade->progress >= 1.0f) {
        fade->active = 0;
        creature->flags = flags & 0xfeffffff;
        if (fade->sound) {
            actor_sound_stop(fade->sound, 0.0f);
            fade->sound = 0;
        }
    }
}
