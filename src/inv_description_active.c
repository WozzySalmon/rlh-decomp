/* inv_description_active 0x1787e0: 1 while R2 is held (pad bit 0x2) and at
 * least one weapon is carried: the weapons page then shows the weapon's
 * description (verified from the disassembly; role from the port's notes). */
#include "camera_actor.h"
#include "inventory_menu.h"

int inv_description_active(void)
{
    if (pad_buttons & 0x2) {
        if (inventory_weapon_count() != 0)
            return 1;
    }
    return 0;
}
