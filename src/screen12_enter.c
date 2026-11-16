/* screen12_enter 0x179f18: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Asks the banner panel to show the journal's help line and sets the journal view's active flag (0x30fd40,
 * saved; screen12_draw reads it) to 1 (verified from the disassembly). */
#include "journal.h"
#include "screen.h"

void screen12_enter(void)
{
    screen_request_push(&banner_panel, (int)journal_help_text, 0, 1);
    journal_view.active = 1;
}
