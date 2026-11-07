/* ingame_menu_poll 0x172af0: if the in-game menu was requested, opens it,
 * clears the request and the pressed buttons and returns 1, else 0 (verified). */
#include "screen.h"
#include "state.h"

int ingame_menu_poll(void)
{
    if (menu_request) {
        ingame_menu_open();
        menu_request = 0;
        pad_pressed = 0;
        return 1;
    }
    return 0;
}
