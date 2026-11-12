/* automap_close_reset 0x16a420: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Closing the automap page clears its
 * opened flag (verified). Its one argument, the menu view screen09_exit passes, is not read (inferred: the
 * caller sets a0 and this code only jumps on). */
#include "screen.h"

void automap_close_reset(void *view)
{
    automap_clear_flag();
}
