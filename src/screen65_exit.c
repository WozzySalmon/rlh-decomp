/* screen65_exit 0x16dba8: resets the chapter choice to 0 (verified). */
#include "screen.h"

void screen65_exit(void)
{
    menu_block.bytes[4] = 0;
}
