/* hud_object 0x169f28: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the original builds the
 * address as two runtime sums: the record table's 0x104th entry (0x2e1bc0) plus -0x104 records (0xffff2cc0), added
 * before index*0xd0, which only an int address local gives).
 * The menu model of a HUD object index 0x104-0x171,
 * else 0 (verified). */
#include "screen.h"

MenuModel *hud_object(int index)
{
    MenuModel *model = 0;

    if ((unsigned int)(index - 0x104) < 0x6e) {
        /* the original builds &menu_models[index] from the record table's
         * 0x104th entry (0x2e1bc0): back 0x104 records (0xd340 bytes) and
         * on by `index` (verified from the words: the two constants it
         * adds, 0x2e1bc0 and 0xffff2cc0, in registers). */
        int base = (int)&menu_models[0x104];

        base -= 0xd340;
        model = (MenuModel *)(base + index * 0xd0);
    }
    return model;
}
