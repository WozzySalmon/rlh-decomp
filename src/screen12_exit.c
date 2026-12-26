/* screen12_exit 0x179f58: Closes the journal's help line on the banner panel and clears the journal view's active flag
 * (verified from the disassembly). */
#include "journal.h"
#include "screen.h"

void screen12_exit(void)
{
    screen_request_close(&banner_panel, (int)journal_help_text);
    journal_view.active = 0;
}
