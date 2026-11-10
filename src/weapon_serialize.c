/* weapon_serialize 0x145f10: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads the item's own data, then the
 * weapon's rounds loaded (+0x18c), +0x1bc, damage (+0x194), alternate
 * damage (+0x1c4), +0x1b0, magazine size (+0x1ac) and slot (+0x24c).
 * Returns the bytes used. */
#include "weapon.h"
#include "item.h"


int weapon_serialize(Weapon *weapon, int mode, char *buffer)
{
    char *start = buffer;
    char *w = (char *)weapon;

    buffer += item_serialize(&weapon->actor, mode, buffer);
    buffer += serialize_u32(&weapon->ammo, buffer, mode);
    buffer += serialize_u32(w + 0x1bc, buffer, mode);
    buffer += serialize_u32(&weapon->damage, buffer, mode);
    buffer += serialize_u32(&weapon->alt_damage, buffer, mode);
    buffer += serialize_u32(w + 0x1b0, buffer, mode);
    buffer += serialize_u32(&weapon->capacity, buffer, mode);
    buffer += serialize_u32(w + 0x24c, buffer, mode);
    return buffer - start;
}
