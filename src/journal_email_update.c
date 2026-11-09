/* journal_email_update 0x102b50: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Update of the journal-email entity: a tail call of scriptent_update_common (verified: disassembly). */
#include "scriptent.h"

void journal_email_update(Actor *actor)
{
    scriptent_update_common(actor);
}
