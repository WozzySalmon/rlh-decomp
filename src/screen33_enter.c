/* screen33_enter 0x169ae0: entering the main menu: clears the idle clock
 * and the sub-mode, and shows the labels (verified). */
#include "screen.h"

void screen33_enter(void)
{
    menu_idle_start = 0;
    menu_labels_shown = 1;
    game_sub_mode = 0;
}
