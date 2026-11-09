/* journal_entry_update 0x102be0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Update of the journal-entry entity: a tail call of scriptent_update_common (verified: disassembly). */
#include "scriptent.h"

void journal_entry_update(Actor *actor)
{
    scriptent_update_common(actor);
}
