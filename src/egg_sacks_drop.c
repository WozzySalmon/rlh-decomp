/* egg_sacks_drop 0x12f528: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the original
 * evaluates the player's position twice (the first copy to a dead local, in field-by-field float copies), and
 * reads the sack's fields off one base at +0x168).
 * Drops every sack not yet dropped above the player: remembers the player's height, and for each sack sets its
 * fall time from the height and its gravity (sqrt(2 * height / (gravity * 9.8)), plus the clip length when it has
 * the clip), starts the clip, picks a distinct random spot around the player (8 units spread) and drops it there,
 * then starts sound 0x121 on it (inferred roles; sequence verified). */
#include "egg.h"
#include "player.h"
#include "anim.h"

void egg_sacks_drop(void)
{
    RwV3d first;   /* a copy of the position nothing reads: the original makes it (its first position read) */
    RwV3d player_pos;
    RwV3d spot;
    RwV3d drop;
    int n;
    int i;

    if (egg_sacks_pending <= 0)
        return;
    {
        RwV3d *q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;

        first.x = q->x;
        first.y = q->y;
        first.z = q->z;
    }
    n = 0;
    {
        RwV3d *q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;

        player_pos.x = q->x;
        player_pos.y = q->y;
        player_pos.z = q->z;
    }
    egg_player_y = player_pos.y;
    player_pos.y = egg_ground_y;
    for (i = 0; i < egg_sack_count; i++) {
        EggSack *sack;
        char *d;
        float t;

        if (egg_sack_table[i].dropped != 0)
            continue;
        sack = (EggSack *)egg_sack_table[i].sack;
        if (sack == 0)
            continue;
        d = ACTOR_DATA(sack);
        egg_sack_table[i].dropped = 1;
        t = vu0_sqrt(((egg_ground_y - egg_player_y) + (egg_ground_y - egg_player_y)) / (*(float *)(d + 36) * 9.8f));
        if (anim_clip_lookup(104, sack->actor.anim->group)) {
            actor_start_clip(&sack->actor, 104, 18);
            t = t + anim_clip_length(sack->actor.anim);
        }
        egg_sack_find_spot(&spot, &player_pos, n == 0, 8.0f);
        n++;
        *(float *)(d + 92) = t;
        drop.x = spot.x;
        drop.y = spot.y;
        drop.z = spot.z;
        egg_sack_drop_one(&sack->actor, &drop);
        *(int *)(d + 68) = actor_play_sound(289, &sack->actor, 0, 0.0f, 0.0f, 0);
    }
}
