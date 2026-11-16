/* player_ladder_step 0x139c40: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the data block at
 * +0x168 through its own pointer, the way the original keeps it in s1).
 * While the ladder clip plays (0xd0), counts the ladder timer down; while it is
 * still above 0 it keeps the climb clip going (mode 0x1006 with anim mode bit 2, else 0x42) and sets
 * PLAYER_ONESHOT_CLIP, otherwise it gives gravity back and returns to the previous state (verified from the
 * words). */
#include "player.h"

/* The data block (+0x168 on) is read through its own pointer: the original keeps p + 0x168 in s1 and reads
 * ladder_timer (+0x80), upper_request (+0xa4) and weapon (+0x74) off it. */
#define PF(field) (*(typeof(((Player *)0)->field) *)(base + ((int)&((Player *)0)->field - 0x168)))

void player_ladder_step(Player *p)
{
    AnimState *anim = p->actor.anim;
    char *base = ACTOR_DATA(&p->actor);

    if (anim->clip == PLAYER_LADDER_CLIP) {
        PF(ladder_timer) = PF(ladder_timer) - 1.0f;
        if (PF(ladder_timer) > 0.0f) {
            int mode = (anim->mode & 4) ? 0x1006 : 0x42;

            actor_start_clip(&p->actor, PLAYER_LADDER_CLIP, mode);
            p->state = PLAYER_LADDER_STATE;
            return;
        }
        actor_enable_gravity(&p->actor);
    }
    player_end_state(p, p->state_return);
    if (p->state != PLAYER_DEAD && p->state != PLAYER_SCRIPTED)
        p->actor.anim->playing = 1;
    if (PF(upper_request) == 3)
        player_equip_weapon(p, PF(weapon));
    else if (p->state == PLAYER_WEAPON_POSE)
        actor_start_clip(&p->actor, player_pose_clip(p), 0x51);
}
