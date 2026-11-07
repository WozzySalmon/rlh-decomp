/* player_find_lock_target 0x13b060: picks the creature the player locks onto: the one in the narrow cone, or the wide one when the narrow is far (twice) away; mode bit 0 set uses the wide cone only. */
#include "player.h"
#include "path.h"

Actor *player_find_lock_target(Player *p, Actor *prefer, int mode, int flag)
{
    float range = 200.0f;
    Actor *narrow, *wide;

    if (p->weapon)
        range = p->weapon->lock_range;
    if (prefer && prefer->class_flags != 4)
        prefer = 0;
    if (flag)
        return actor_find_target(&p->actor, 4, prefer, mode, 180.0f, range);
    if ((mode ^ 1) & 1) {
        float d_narrow, d_wide;
        RwV3d *from, *a, *b;

        narrow = actor_find_target(&p->actor, 4, prefer, mode, 180.0f, range);
        wide = actor_find_target(&p->actor, 4, prefer, mode, 360.0f, range);
        if (narrow == 0 || wide == 0)
            return narrow ? narrow : wide;
        from = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
        a = narrow->attach ? actor_target_position(narrow->attach) : &narrow->pos;
        d_narrow = vec3_distance(from, a);
        from = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
        b = wide->attach ? actor_target_position(wide->attach) : &wide->pos;
        d_wide = vec3_distance(from, b);
        if (d_wide + d_wide < d_narrow)
            return wide;
        return narrow;
    }
    return actor_find_target(&p->actor, 4, prefer, mode, 360.0f, 999.8f);
}
