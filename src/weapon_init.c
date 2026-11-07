/* weapon_init 0x1459a8: gives the weapon its model, clears its effect
 * actor (+0x240) and effect handle (+0x248) and its state flags (+0x264),
 * hides it when mode_flags has bit 0x8000 (actor flag 0x80), then runs
 * item_init. */
#include "weapon.h"

int item_init(Actor *actor);   /* 0x127508 */

int weapon_init(Weapon *weapon)
{
    actor_change_model(&weapon->actor, weapon->model);
    weapon->effect_actor = 0;
    weapon->effect_handle = 0;
    if (weapon->mode_flags & 0x8000)
        weapon->actor.flags |= 0x80;
    weapon->state_flags = 0;
    return item_init(&weapon->actor);
}
