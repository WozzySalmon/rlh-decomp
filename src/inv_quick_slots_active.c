/* inv_quick_slots_active 0x16bb20: 1 when the L2 bit (bit 0 of the held
 * pad bits) is held and the player has a weapon for a quick slot (verified). */
#include "screen.h"
#include "camera_actor.h"
#include "weapon.h"
#include "inventory.h"

int inv_quick_slots_active(void)
{
    if ((pad_buttons & 1) && inventory_weapon_count() != 0)
        return 1;
    return 0;
}
