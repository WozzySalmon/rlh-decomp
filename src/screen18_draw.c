/* screen18_draw 0x16bf60: Screen 18 draws as screen 9 does (a jump to screen09_draw; verified). */
#include "ui_draw.h"
#include "ingame_menu.h"

void screen18_draw(void)
{
    screen09_draw();
}
