/* screen36_exit 0x17b478: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The message box screen closes; clears its active flag. */
#include "screen.h"
#include "message_box.h"

void screen36_exit(void)
{
    message_box.active = 0;
}
