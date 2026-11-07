/* player_move_speed 0x138da8: how fast the player is moving, in walk units:
 * 2 while running (states 0x34-0x36 or a run clip), 1 + stick length in
 * state 0x30 on a walk clip, 1 for other walking states, else 0. */
#include "player.h"

float player_move_speed(Player *p)
{
    int state = p->state;
    int clip;

    if ((unsigned int)(state - 0x34) < 3)
        return 2.0f;
    clip = p->actor.anim->clip;
    if (clip == 0x2a || clip == 0x35)
        return 2.0f;
    if ((unsigned int)(state - 0x28) >= 10)
        return (clip == 0x29 || clip == 0x34) ? 1.0f : 0.0f;
    if (state != 0x30)
        return 1.0f;
    return player_stick_magnitude() + 1.0f;
}
