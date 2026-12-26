/* screen42_draw 0x141e58: Draws screen 42 as screen 10 (verified: a tail call). */
#include "screen.h"
#include "inventory_menu.h"

void screen42_draw(void)
{
    screen10_draw();
}
