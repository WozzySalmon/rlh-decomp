/* item_template_find 0x1b3f90: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The item template (0x100 bytes, id at +0xc)
 * with this id, 0 if none. */
#include "inventory.h"

Actor *item_template_find(int type)
{
    int i;

    for (i = 0; i < item_template_count; i++) {
        char *t = (char *)item_templates + i * 0x100;
        if (*(int *)(t + 0xc) == type)
            return (Actor *)t;
    }
    return 0;
}
