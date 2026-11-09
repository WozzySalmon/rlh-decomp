/* player_sidestep 0x198968: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Plays Nick's sidestep clip (45 when direction is 1, else 46; verified) unless it is already
 * playing, then steps him forward by speed (move_forward_step). Roles inferred. */
#include "player.h"
#include "npc.h"

void player_sidestep(Player *p, int direction, float speed)
{
    int clip = direction == 1 ? 45 : 46;

    if (p->actor.anim->clip != clip)
        actor_start_clip(&p->actor, clip, 17);
    move_forward_step(&p->actor, speed);
}
