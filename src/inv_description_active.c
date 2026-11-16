/* inv_description_active 0x1787e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the pad
 * bits read through the pad port record (pad_ports[0].buttons), a struct bigger than 8 bytes, so the game builds
 * their address with lui + %lo and the load lands after the frame's addiu).
 * 1 while R2 is held (pad bit 0x2) and at
 * least one weapon is carried: the weapons page then shows the weapon's
 * description (verified from the disassembly; role from the port's notes). */
#include "camera_actor.h"
#include "inventory_menu.h"
#include "input.h"

int inv_description_active(void)
{
    if (pad_ports[0].buttons & 0x2) {
        if (inventory_weapon_count() != 0)
            return 1;
    }
    return 0;
}
