/* player_start_weapon_draw_or_stow 0x139018: starts the weapon draw or
 * holster: sets `state`, then (holding a weapon, and not the pistol when
 * `check_pistol`) upper request 2, upper-body mode UPPER_DRAW, PLAYER_UPPER_ONCE with
 * `state` to return to. Returns 1 if armed that way. */
#include "player.h"

int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol)
{
    p->state = state;
    player_start_clip_unless_playing(p, 1, 1);
    if (!actor_is_weapon(p->weapon))
        return 0;
    if (check_pistol && p->weapon_type == WEAPON_FIRST_TYPE)
        return 0;
    p->upper_request = 2;
    p->actor.anim->state = UPPER_DRAW;
    player_start_clip_unless_playing(p, 1, 1);
    p->state_return = state;
    p->state = PLAYER_UPPER_ONCE;
    return 1;
}
