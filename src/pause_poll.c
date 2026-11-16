/* pause_poll 0x172b30: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the pressed word read as
 * its PadPort field (pad_ports[0].word_108, 0x34fdc0 + 0x108), so its address is built once and reused; the early
 * exits as nested ifs with one 'return 0' after them, which keeps the shared return block past the tail and lets
 * the frame and actor tests carry 'move v0,0' in their delay slots; the mask as an unsigned '& ~0x800u' (lui
 * 0xffff, ori 0xf7ff); and black_tint and pause_banner_screen as OWN, so their offset-0 loads come out gp-relative
 * as the original's).
 * Select (pad bit 0x800) pauses: once the level has run
 * 31 updates, with the player shown and no fade running, it shows the pause
 * banner, pushes screen 2 and starts the black tint; the button is consumed
 * and 1 returned, else 0 (verified; roles inferred). */
#include "screen.h"
#include "state.h"
#include "gameplay.h"

OWN(0x40fc30, unsigned char black_tint[4]);      /* screen.h names it; the original reaches it gp-relative, so it is this file's own */
OWN(0x40fc4c, int pause_banner_screen);          /* screen.h names it; gp-relative in the original */

/* word_108 of the live pad port is the pressed-button mask: 0x34fdc0 + 0x108
 * is 0x34fec8, the word screen.h calls pad_pressed. */
int pause_poll(void)
{
    if (pad_ports[0].word_108 & 0x800) {
        if (state_frame_counter >= 31) {
            if ((controlled_actor->flags & 0x200000) == 0) {
                if (fade_idle()) {
                    screen_request_push(&banner_panel, pause_banner_screen, 0, 1);
                    screen_push_enter(2, 1);
                    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
                    pad_ports[0].word_108 = pad_ports[0].word_108 & ~0x800u;
                    return 1;
                }
            }
        }
    }
    return 0;
}
