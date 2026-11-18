/* creature_dead_fade_step 0x11d040: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * float temporaries reuse one pinned register each (z fill then lowered y in $f0, progress then the z reload in
 * $f1) and the x store sits before the y and z stores).
 * One step of a dead creature's fade
 * (record in Creature.partner): advances its progress by its rate, sets the
 * position to the attach / own position with Y set to the record's base Y
 * lowered by progress times depth, and at 1.0 clears the record's active word and flag 0x1000000 and
 * stops its sound. */
#include "creature.h"

void creature_dead_fade_step(Creature *creature)
{
    DeadFade *fade = (DeadFade *)creature->partner;
    register RwV3d *p asm("$4");   /* nudge: p lives in a0 */
    RwV3d *pos;
    unsigned int flags;
    float x;
    RwV3d at;
    /* Reusing each float temporary keeps the original's lifetimes; no value changes. */
    register float t0 asm("$f0");  /* nudge: z fill, then the lowered y, both in $f0 */
    register float t1 asm("$f1");  /* nudge: progress, then the z reload, both in $f1 */

    if (!fade)
        return;
    fade->progress += fade->rate;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    pos = &creature->pos;
    x = p->x;
    at.x = x;
    at.y = p->y;
    t0 = p->z;
    at.z = t0;
    flags = creature->flags | 0x2000000;
    creature->flags = flags;
    t1 = fade->progress;
    t0 = fade->base_y - t1 * fade->depth;
    at.y = t0;
    creature->pos.x = x;
    pos->y = at.y;
    t1 = at.z;
    pos->z = t1;

    if (fade->progress >= 1.0f) {
        fade->active = 0;
        creature->flags = flags & 0xfeffffff;
        if (fade->sound) {
            actor_sound_stop(fade->sound, 0.0f);
            fade->sound = 0;
        }
    }
}
