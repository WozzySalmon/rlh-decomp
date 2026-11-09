/* journal_email_init 0x102b58: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Init of the journal-email entity: a tail call of scriptent_init_common, which arms it (verified: disassembly). */
#include "scriptent.h"

void journal_email_init(Actor *actor)
{
    scriptent_init_common(actor);
}
