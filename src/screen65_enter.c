/* screen65_enter 0x16db98: resets the chapter choice to 0 (verified). */
#include "screen.h"

void screen65_enter(void)
{
    menu_block.bytes[4] = 0;
}
