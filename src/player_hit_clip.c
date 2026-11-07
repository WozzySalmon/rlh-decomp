/* player_hit_clip 0x138b48: the clip for a hit on the player. While
 * stunned (0x1c) or dead (0x15) it is one of two down clips by the sign of
 * a random bell number (only if the down flag is 1 or he is dead; else 0);
 * otherwise it is the clip for the side the hit came from, 248-251.
 * *flag gets 1 when the side was worked out, *side the side (either may be
 * null). */
#include "player.h"
#include "rand.h"

int player_hit_clip(Player *p, Actor *from, int *side_out, int *flag)
{
    RwV3d a, b;
    RwV3d *pa, *pb;
    RwV3d *v;
    int side;

    if (p->state == 0x1c || p->state == 0x15) {
        if (flag)
            *flag = 0;
        if (player_down_flag != 1 && p->state != 0x15)
            return 0;
        return player_down_clips[rand_bell() < 0.0f ? 1 : 0];
    }

    if (p->actor.attach) {
        RwV3d *q = (RwV3d *)((char *)path_point_position(p->actor.attach) + 0x20);
        a = *q;
    } else {
        a = p->actor.forward;
    }
    if (p->actor.attach) {
        v = path_point_position(p->actor.attach);
        b.x = -v->x;
        b.y = -v->y;
        b.z = -v->z;
    } else {
        b.x = -p->actor.right.x;
        b.y = -p->actor.right.y;
        b.z = -p->actor.right.z;
    }
    vec_rotate_y_table(&a, -0.78539816f);
    vec_rotate_y_table(&b, -0.78539816f);

    pa = &p->actor.pos;
    if (p->actor.attach)
        pa = actor_target_position(p->actor.attach);
    pb = &from->pos;
    if (from->attach)
        pb = actor_target_position(from->attach);
    side = hit_side(pa, &a, &b, pb, 0);
    if (flag)
        *flag = 1;
    if (side_out)
        *side_out = side;
    return player_hit_side_clips[side];
}
