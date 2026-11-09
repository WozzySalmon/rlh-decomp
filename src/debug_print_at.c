/* debug_print_at 0x1b01c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the debug text cursor to (x, y) (this file's own words 0x4103a4 and 0x4103a8), formats the message into a 256-byte stack buffer with
 * vsprintf when the format string is not empty, then sets the end-of-text position to x + 9 pixels per character of the buffer and the same y
 * (verified from the words). The original measures the buffer even when the format is empty (uninitialised stack; verified: the strlen is
 * after the branch's target). The argument slots a3..t3 are saved to the stack for vsprintf, as debug_printf does. */

#include "system.h"

OWN(0x4103a4, int debug_print_x);
OWN(0x4103a8, int debug_print_y);
OWN(0x4103ac, int debug_print_end_x);
OWN(0x4103b0, int debug_print_end_y);

void debug_print_at(int x, int y, const char *format, ...)
{
    char text[256];
    char *args = (char *)__builtin_next_arg(format) - 40;

    debug_print_x = x;
    debug_print_y = y;
    if (*format)
        vsprintf(text, format, args);
    debug_print_end_x = debug_print_x + strlen(text) * 9;
    debug_print_end_y = debug_print_y;
}
