/* player_run_clip 0x138ee8: The run clip: 0x2a, or 0x35 holding a weapon whose raised flag is set.
 * Written this way to match: the weapon is read through the player data base (+0x168) and both tests are one if (armed
 * && raised) return 0x35. */
#include "player.h"

/* The player's own words (+0x168 on) are read through a base pointer: the original keeps p + 0x168 in s0 and reads
 * the weapon (+0x74) off it. */
#define PF(field) (DATA_OWNER(Player, base)->field)

int player_run_clip(Player *p)
{
    char *base = ACTOR_DATA(&p->actor);

    if (actor_is_weapon(PF(weapon)) && (PF(weapon)->mode_flags & 1))
        return 0x35;
    return 0x2a;
}
