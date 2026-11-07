/* menu_model 0x169f00: menu model record number `index` (0xd0 bytes each,
 * table at 0x2d4880; verified). */
#include "screen.h"

MenuModel *menu_model(int index)
{
    return &menu_models[index];
}
