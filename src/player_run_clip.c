/* player_run_clip 0x138ee8: the run clip: 0x2a, or 0x35 holding a weapon
 * whose raised flag is set. */
#include "player.h"

int player_run_clip(Player *p)
{
    if (actor_is_weapon(p->weapon))
        return (p->weapon->mode_flags & 1) ? 0x35 : 0x2a;
    return 0x2a;
}
