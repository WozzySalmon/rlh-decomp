/* player_hit_clip 0x138b48: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 124 words, original 124; the
 * facing vector's x is in f0 where the original has f1, in both arms; 2026-11-20: was a forced match, its register
 * pin dropped by the owner's rule of 2026-11-19). The forced match's notes: per-arm float locals for b make the
 * scheduler batch the loads as the original does, the a block copies x inside each arm (pinned to $f1) and pa/pb
 * are conditional expressions.
 * The clip for a hit on the player. While
 * stunned (PLAYER_STUNNED) or dead (PLAYER_DEAD) it is one of two down clips by the sign of
 * a random bell number (only if the down flag is 1 or he is dead; else 0);
 * otherwise it is the clip for the side the hit came from, 248-251.
 * *flag gets 1 when the side was worked out, *side the side (either may be
 * null). */
#include "player.h"
#include "rand.h"

OWN(0x40f728, int player_down_clips[2]);   /* player.h names it */
OWN(0x40f750, int player_down_flag);       /* player.h names it */

int player_hit_clip(Player *p, Actor *from, int *side_out, int *flag)
{
    RwV3d a, b;
    RwV3d *pa, *pb, *v;
    float ax;
    int side;

    if (p->state == PLAYER_STUNNED || p->state == PLAYER_DEAD) {
        if (flag)
            *flag = 0;
        if (player_down_flag != 1 && p->state != PLAYER_DEAD)
            return 0;
        return player_down_clips[rand_bell() < 0.0f ? 1 : 0];
    }

    /* a: the attach's path point at row +0x20, else forward */
    if (p->actor.attach) {
        v = (RwV3d *)((char *)path_point_position(p->actor.attach) + 0x20);
        ax = v->x;
    } else {
        ax = p->actor.forward.x;
        v = &p->actor.forward;
    }
    a.x = ax;
    a.y = v->y;
    a.z = v->z;

    /* b: minus the attach's path point at +0, else minus right */
    if (p->actor.attach) {
        float bx, by, bz;

        v = path_point_position(p->actor.attach);
        bx = -v->x;
        by = -v->y;
        bz = -v->z;
        b.x = bx;
        b.y = by;
        b.z = bz;
    } else {
        float bx, by, bz;

        v = &p->actor.right;
        bx = -v->x;
        by = -v->y;
        bz = -v->z;
        b.x = bx;
        b.y = by;
        b.z = bz;
    }
    vec_rotate_y_table(&a, -0.78539816f);
    vec_rotate_y_table(&b, -0.78539816f);

    pa = p->actor.attach ? actor_target_position(p->actor.attach) : &p->actor.pos;
    pb = from->attach ? actor_target_position(from->attach) : &from->pos;
    side = hit_side(pa, &a, &b, pb, 0);
    if (flag)
        *flag = 1;
    if (side_out)
        *side_out = side;
    return player_hit_side_clips[side];
}
