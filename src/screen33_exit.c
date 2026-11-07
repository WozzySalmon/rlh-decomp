/* screen33_exit 0x169af8: leaving the main menu: clears the labels flag
 * (0x40fc20; verified). */
#include "screen.h"

void screen33_exit(void)
{
    menu_labels_shown = 0;
}
