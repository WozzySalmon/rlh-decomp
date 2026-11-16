/* screen36_enter 0x17b488: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The message box screen opens; sets its active flag. */
#include "screen.h"
#include "message_box.h"

void screen36_enter(void)
{
    message_box.active = 1;
}
