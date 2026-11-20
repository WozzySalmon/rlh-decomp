/* player_run_clip 0x138ee8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * weapon is read through the player data base (+0x168) and both tests are one if (armed && raised) return 0x35;
 * it was a forced match before, with the returned clip pinned to $2).
 * The run clip: 0x2a, or 0x35 holding a weapon
 * whose raised flag is set. */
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
