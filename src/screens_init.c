/* screens_init 0x172df8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * At game start: builds the menu-model matrix, pushes screen 0, calls the init callback
 * (slot 4, +0x10) of each of the 69 screens that has one, and clears menu_request (verified from the words). */
#include "level.h"
#include "screen.h"

OWN(0x40fc58, int menu_request);   /* screen.h names it */

void screens_init(void)
{
    int i;

    menu_model_matrix_init();
    screen_push_enter(0, 0);
    for (i = 68; i >= 0; i--) {
        if (screen_table[68 - i]->init)
            screen_table[68 - i]->init();
    }
    menu_request = 0;
}
