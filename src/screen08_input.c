/* screen08_input 0x1704d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Input for the debug level-select screen (screen 8). While a request is pending (debug_menu_state: 1 start, 2
 * cancel,
 * 3 a variant of start that no code here sets) and the banner fade is over: sub-mode 0; for 1 and 3 pops to the game, requests the chosen
 * level, sets the load mode (2 for state 3, else 1) and the controlled actor's hit points to 300; otherwise pops the screen; then the request
 * is cleared. Then reads the pad: bit 0x40 starts (state 1) and bits 0x800, 0x100 and 0x10 cancel (state 2), each closing the banner panel's
 * screen; bits 0x20 / 0x80 change the page (clamped to 0, so there is only one) and a page change resets the cursor; the up / down pad bits
 * (0x1000, 0x4000) start a scroll (debug_menu_pulse 4 or -4, wrapping the cursor round the list), and the scroll runs in steps of 4 until
 * it reaches 22, when the cursor moves one row (verified from the words; roles inferred). */
#include "screen.h"
#include "ui_draw.h"
#include "save.h"
#include "gameplay.h"
#include "actor.h"

OWN(0x40fc4c, int pause_banner_screen);
OWN(0x40fc54, int debug_menu_pulse);        /* the scroll animation's step: 0 idle, else grows by 4 each update from +-4 */
OWN(0x40fc60, int debug_menu_cursor);
OWN(0x40fc64, int debug_menu_page);
OWN(0x40fc70, DebugMenuList debug_menu_lists[1]);
OWN(0x40fdac, unsigned char debug_menu_state);   /* 0 none, 1 start the chosen level, 2 cancel, 3 start (variant) */

void screen08_input(void)
{
    int level;
    int old_page;

    if (debug_menu_state) {
        if (fade_active())
            return;
        game_sub_mode = 0;
        if (debug_menu_state == 1 || debug_menu_state == 3) {
            screen_pop_to_game();
            if (debug_menu_page != 69)
                level = debug_menu_lists[debug_menu_page].ids[debug_menu_cursor];
            else
                level = debug_menu_cursor;
            level_request(level);
            save_set_load_mode(debug_menu_state == 3 ? 2 : 1);
            ACTOR_HEALTH(controlled_actor) = 300;
        } else {
            screen_pop();
        }
        debug_menu_state = 0;
    }
    if (pad_ports[0].pressed & 0x40) {
        debug_menu_state = 1;
        screen_request_close(&banner_panel, pause_banner_screen);
    } else if (pad_ports[0].pressed & 0x800) {
        debug_menu_state = 2;
        screen_request_close(&banner_panel, pause_banner_screen);
    } else if (pad_ports[0].pressed & 0x100) {
        debug_menu_state = 2;
        screen_request_close(&banner_panel, pause_banner_screen);
    } else if (pad_ports[0].pressed & 0x10) {
        debug_menu_state = 2;
        screen_request_close(&banner_panel, pause_banner_screen);
    }
    old_page = debug_menu_page;
    if (pad_ports[0].pressed & 0x20) {
        debug_menu_page++;
        if (debug_menu_page > 0)
            debug_menu_page = 0;
    }
    if (pad_ports[0].pressed & 0x80) {
        debug_menu_page--;
        if (debug_menu_page < 0)
            debug_menu_page = 0;
    }
    if (old_page != debug_menu_page)
        debug_menu_cursor = 0;
    if (debug_menu_pulse == 0) {
        if (pad_ports[0].buttons_last & 0x1000) {
            debug_menu_pulse = 4;
            if (debug_menu_cursor <= 0)
                debug_menu_cursor = ((DebugMenuCount *)&debug_menu_lists[0].count)[debug_menu_page].count;
        } else if (pad_ports[0].buttons_last & 0x4000) {
            debug_menu_pulse = -4;
            if (debug_menu_cursor >= ((DebugMenuCount *)&debug_menu_lists[0].count)[debug_menu_page].count - 1)
                debug_menu_cursor = -1;
        }
    } else if (debug_menu_pulse < 0) {
        debug_menu_pulse -= 4;
    } else {
        debug_menu_pulse += 4;
    }
    if ((debug_menu_pulse < 0 ? -debug_menu_pulse : debug_menu_pulse) >= 22) {
        if (debug_menu_pulse < 0)
            debug_menu_cursor++;
        else
            debug_menu_cursor--;
        debug_menu_pulse = 0;
    }
}
