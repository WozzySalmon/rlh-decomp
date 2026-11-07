/* hud_object 0x169f28: the menu model of a HUD object index 0x104-0x171,
 * else 0 (verified). */
#include "screen.h"

MenuModel *hud_object(int index)
{
    if ((unsigned int)(index - 0x104) < 0x6e)
        return &menu_models[index];
    return 0;
}
