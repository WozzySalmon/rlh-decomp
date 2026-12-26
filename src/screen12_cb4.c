/* screen12_cb4 0x179f08: Sets the journal sub-page to the entry list (verified from the disassembly). */
#include "journal.h"

void screen12_cb4(void)
{
    journal_view.substate = JOURNAL_LIST;
}
