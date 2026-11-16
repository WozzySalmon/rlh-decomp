/* screen12_enter 0x179f18: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Asks the banner panel to show the journal's help line and sets the journal view's word at +0xb8 (0x30fd40,
 * saved; read by screen12_draw as the demo-lock flag) to 1 (verified from the disassembly). */
#include "journal.h"
#include "screen.h"

void screen12_enter(void)
{
    screen_request_push(&banner_panel, (int)journal_help_text, 0, 1);
    journal_view.unknown_b8 = 1;
}
