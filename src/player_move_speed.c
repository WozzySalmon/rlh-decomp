/* player_move_speed 0x138da8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the return-0.0f
 * case is the fallthrough of one OR test and the walk block carries both the 1.0f and stick returns).
 * How fast the player is moving, in walk units: 2 while running (states PLAYER_RUN_FORWARD to
 * PLAYER_MOVE_RUN or a run clip), 1 + stick length in PLAYER_STICK_MOVE on a walk clip, 1 for the other
 * walking states, else 0. The walk range
 * and the two walk clips share one block that ends in the 1.0f return; only the stick return calls. */
#include "player.h"

float player_move_speed(Player *p)
{
    int state = p->state;
    int clip;

    if ((unsigned int)(state - PLAYER_RUN_FORWARD) < 3)
        return 2.0f;
    clip = p->actor.anim->clip;
    if (clip == 0x2a || clip == 0x35)
        return 2.0f;
    if ((unsigned int)(state - PLAYER_WALK_BACK) < 10 || clip == 0x29 || clip == 0x34) {
        if (state != PLAYER_STICK_MOVE)
            return 1.0f;
        return player_stick_magnitude() + 1.0f;
    }
    return 0.0f;
}
