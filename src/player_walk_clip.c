/* player_walk_clip 0x138e60: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the held
 * weapon is read off the player's own words (base +0x168, +0x74), as player_equip_weapon does).
 * The walk clip: 0x29 (0x95 armed), or 0x34
 * holding a weapon whose raised flag is set. The held weapon is read off the player's own words (+0x168 base, +0x74), as the original does. */
#include "player.h"

int player_walk_clip(Player *p)
{
    char *data = ACTOR_DATA(&p->actor);
    int clip = player_clip_armed(p, 0x29, 0x95);

    if (clip == 0x29 && actor_is_weapon(*(Weapon **)(data + 0x74)) && ((*(Weapon **)(data + 0x74))->mode_flags & 1))
        clip = 0x34;
    return clip;
}
