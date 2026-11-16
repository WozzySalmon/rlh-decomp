/* player_dodge_step 0x13b228: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the player's
 * data base is built once (ACTOR_DATA), the dodge vector is copied to a local first, last_pos is copied member by
 * member through a pointer, the two position reads are separate variables, the stack locals are v, to, move in
 * that order and the target's x, y, z are read into float locals before the adds).
 * Each update of a dodge moves the player a sixth of the dodge vector while the countdown runs; at its end returns
 * to PLAYER_IDLE (PLAYER_WEAPON_POSE when armed). */
#include "player.h"

void player_dodge_step(Player *p)
{
    float px, py, pz;
    RwV3d v, to, move, *pos, *pos2, *lp;
    char *d = ACTOR_DATA(&p->actor);
    int t = player_dodge_timer;

    if (t != 0) {
        player_dodge_timer = t - 1;
        if (t - 1 > 0) {
            v.x = dodge_vector[0];
            v.y = dodge_vector[1];
            v.z = dodge_vector[2];
            pos = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            lp = &p->actor.last_pos;
            p->actor.last_pos.x = pos->x;
            lp->y = pos->y;
            lp->z = pos->z;
            p->actor.flags2 |= ACTOR2_STEPPED;
            pos2 = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
            move.x = v.x * 0.16666667f;
            move.y = v.y * 0.16666667f;
            move.z = v.z * 0.16666667f;
            px = pos2->x;
            py = pos2->y;
            pz = pos2->z;
            to.x = px + move.x;
            to.y = py + move.y;
            to.z = pz + move.z;
            actor_set_body_position(&p->actor, &to);
            return;
        }
    }
    p->state = *(int *)(d + 160) ? PLAYER_WEAPON_POSE : PLAYER_IDLE;
}
