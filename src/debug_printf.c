/* debug_printf 0x1b3868: byte for byte the original's (match_check.py: MATCH, 2026-11-12, debug_draw_enabled
 * declared AT_ABS: the game builds its address in a register of its own (lui v1, then lw v0,8484(v1)), which the
 * plain extern form does not give).
 * Formats into debug_text with vsprintf (the argument
 * registers a1-t3 are saved in 8-byte slots and vsprintf reads them from
 * there: verified from the prologue). If the debug overlay is on it also
 * draws the text at (10, 50). Always returns 0. */
#include "system.h"

int debug_printf(const char *format, ...)
{
    /* __builtin_next_arg is the end of the saved slots; the first is 56 bytes before */
    char *args = (char *)__builtin_next_arg(format) - 56;

    vsprintf(debug_text, format, args);
    if (debug_draw_enabled && debug_draw_ready) {
        view_start_frame(1);
        debug_print_at(10, 50, "%s", debug_text);
        brightness_apply(0, 1);
    }
    return 0;
}
