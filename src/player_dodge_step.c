/* player_dodge_step 0x13b228: each update of a dodge moves the player a sixth of the dodge vector while the countdown runs; at its end returns to state 1 (3 when armed). */
#include "player.h"

void player_dodge_step(Player *p)
{
    RwV3d move, to, *pos;
    float x = dodge_vector[0], y = dodge_vector[1], z = dodge_vector[2];
    int t = player_dodge_timer;

    if (t != 0) {
        player_dodge_timer = t - 1;
        if (t - 1 > 0) {
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            p->actor.last_pos = *pos;
            p->actor.flags2 |= ACTOR2_STEPPED;
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            move.x = x * 0.16666667f;
            move.y = y * 0.16666667f;
            move.z = z * 0.16666667f;
            to.x = pos->x + move.x;
            to.y = pos->y + move.y;
            to.z = pos->z + move.z;
            actor_set_body_position(&p->actor, &to);
            return;
        }
    }
    p->state = p->armed ? 3 : 1;
}
