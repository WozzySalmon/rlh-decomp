/* player_walk_clip 0x138e60: the walk clip: 0x29 (0x95 armed), or 0x34
 * holding a weapon whose raised flag is set. */
#include "player.h"

int player_walk_clip(Player *p)
{
    int clip = player_clip_armed(p, 0x29, 0x95);

    if (clip == 0x29 && actor_is_weapon(p->weapon) && (p->weapon->mode_flags & 1))
        clip = 0x34;
    return clip;
}
