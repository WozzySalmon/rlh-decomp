/* inventory_recipe_matches 0x1b3960: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Nonzero when both items are craftable (types 0x88 to 0xd3) and one of the first's two ingredient ids (data +0x184,
 * +0x18c) equals the second's template id (+0x174) (inferred: function-notes; offsets and compares verified). */
#include "inventory.h"

int inventory_recipe_matches(Weapon *first, Weapon *second)
{
    char *data;

    if (first == 0 || second == 0)
        return 0;
    if ((unsigned int)(first->actor.type - 0x88) >= 0x4c || (unsigned int)(second->actor.type - 0x88) >= 0x4c)
        return 0;
    data = (char *)first + 0x168;
    if (*(int *)(data + 0x1c) == second->kind)
        return 1;
    return *(int *)(data + 0x24) == second->kind;
}
