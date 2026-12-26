/* menu_model 0x169f00: Menu model record number `index` (0xd0 bytes each, table at 0x2d4880; verified).
 * Written this way to match: the address is built as the 0x104th entry (0x2e1bc0) less 0xd340 in an int local, as
 * hud_object does. */
#include "screen.h"

MenuModel *menu_model(int index)
{
    /* like hud_object: the original builds the address from the 0x104th
     * entry (0x2e1bc0) less 0x104 records (0xd340 bytes), then adds
     * index * 0xd0 (verified from the words). */
    int base = (int)&menu_models[0x104];

    base -= 0xd340;
    return (MenuModel *)(base + index * 0xd0);
}
