/* inv_quick_slots_active 0x16bb20: 1 when the L2 bit (bit 0 of the held pad bits) is held and the player has a weapon
 * for a quick slot (verified).
 * Written this way to match: the pad bits read through the pad port record (pad_ports[0].buttons), a struct bigger
 * than 8 bytes, so the game builds their address with lui + %lo and the load lands after the frame's addiu; the plain
 * pad_buttons extern gave the assembler's macro pair, both above it. */
#include "screen.h"
#include "camera_actor.h"
#include "weapon.h"
#include "inventory.h"
#include "input.h"

int inv_quick_slots_active(void)
{
    if ((pad_ports[0].buttons & 1) && inventory_weapon_count() != 0)
        return 1;
    return 0;
}
