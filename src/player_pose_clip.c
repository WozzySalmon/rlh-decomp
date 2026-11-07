/* player_pose_clip 0x138f98: the clip of the weapon pose (state 3): 1
 * (restart) unless a weapon with the raised flag is held, with no draw
 * request (2) and the upper-body mode not 2; then 0x38, or 0x9b when the
 * armed flag is set. */
#include "player.h"

int player_pose_clip(Player *p)
{
    if (!actor_is_weapon(p->weapon))
        return 1;
    if (p->upper_request == 2)
        return 1;
    if (p->actor.anim->state == 2)
        return 1;
    if (!(p->weapon->mode_flags & 1))
        return 1;
    return p->armed ? 0x9b : 0x38;
}
