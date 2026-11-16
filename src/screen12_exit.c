/* screen12_exit 0x179f58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Closes the journal's help line on the banner panel and clears the journal view's word at +0xb8 (verified from
 * the disassembly). */
#include "journal.h"
#include "screen.h"

void screen12_exit(void)
{
    screen_request_close(&banner_panel, (int)journal_help_text);
    journal_view.unknown_b8 = 0;
}
