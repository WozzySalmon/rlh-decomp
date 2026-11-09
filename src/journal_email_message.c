/* journal_email_message 0x102b18: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message handler of the journal-email entity: 0x29 fires it (returns 1); anything else is the common script entity's
 * (verified: disassembly). */
#include "scriptent.h"

int journal_email_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    if (message == 0x29) {
        journal_email_fire(actor);
        return 1;
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
