/* player_ladder_step 0x139c40: while the ladder clip plays, counts the ladder timer down and keeps the climb clip going (state 0x10); when it is out, gives gravity back and returns to the previous state. */
#include "player.h"

void player_ladder_step(Player *p)
{
    AnimState *anim = p->actor.anim;

    if (anim->clip == PLAYER_LADDER_CLIP) {
        p->ladder_timer = p->ladder_timer - 1.0f;
        if (p->ladder_timer > 0.0f) {
            int mode = (anim->mode & 4) ? 0x1006 : 0x42;

            actor_start_clip(&p->actor, PLAYER_LADDER_CLIP, mode);
            p->state = PLAYER_LADDER_STATE;
            return;
        }
        actor_enable_gravity(&p->actor);
    }
    player_end_state(p, p->state_return);
    if (p->state != 0x15 && p->state != PLAYER_SCRIPTED)
        p->actor.anim->playing = 1;
    if (p->upper_request == 3)
        player_equip_weapon(p, p->weapon);
    else if (p->state == 3)
        actor_start_clip(&p->actor, player_pose_clip(p), 0x51);
}
