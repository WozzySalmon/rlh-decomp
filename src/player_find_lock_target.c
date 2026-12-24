/* player_find_lock_target 0x13b060: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the distances
 * take the position ternaries inline as vec3_distance's arguments (each from pointer its own temporary, so the
 * player's comes back in s2 and the second in s1), the main path as an if (narrow && wide) body so it is the
 * fall-through with the narrow ? narrow : wide tail after it, and the wide search's 999.9f corrected from 999.8f
 * (the disassembly's 0x4479f99a)).
 * Picks the creature the player locks onto: the one in the narrow cone, or the wide one when the narrow is far (twice) away; mode bit 0 set uses the wide cone only. */
#include "player.h"
#include "path.h"

Actor *player_find_lock_target(Player *p, Actor *prefer, float range, int mode, int flag)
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

        narrow = actor_find_target(&p->actor, 4, prefer, mode, 180.0f, range);
        wide = actor_find_target(&p->actor, 4, prefer, mode, 360.0f, range);
        if (narrow != 0 && wide != 0) {
            d_narrow = vec3_distance(p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos,
                narrow->attach ? actor_target_position(narrow->attach) : &narrow->pos);
            d_wide = vec3_distance(p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos,
                wide->attach ? actor_target_position(wide->attach) : &wide->pos);
            if (d_wide + d_wide < d_narrow)
                return wide;
            return narrow;
        }
        return narrow ? narrow : wide;
    }
    return actor_find_target(&p->actor, 4, prefer, mode, 360.0f, 999.9f);
}
