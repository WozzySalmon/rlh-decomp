/* inventory_combines_with 0x1b3900: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* inventory_combines_with 0x1b3900: 1 when `item` can be combined with `other`: item's type is 0xae to 0xb0, or one of
 * the three ingredient types in its data block (+0x184, +0x18c, +0x194) equals other's type (inferred: function-notes;
 * the offsets and compares are verified from the words). */
#include "inventory.h"

int inventory_combines_with(Weapon *item, Weapon *weapon)
{
    char *data = (char *)item + 0x168;

    if (item == 0 || weapon == 0)
        return 0;
    if ((unsigned int)(item->actor.type - 0xae) < 3)
        return 1;
    if (*(int *)(data + 0x1c) == weapon->actor.type || *(int *)(data + 0x24) == weapon->actor.type
        || *(int *)(data + 0x2c) == weapon->actor.type)
        return 1;
    return 0;
}
