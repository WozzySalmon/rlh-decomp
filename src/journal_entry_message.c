/* journal_entry_message 0x102b80: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message handler of the journal-entry entity: 0x29 fires it; 0x88 answers whether the queried id equals the
 * entity's value at data +0x44; the rest are the shared script entity's (verified: disassembly). */
#include "scriptent.h"

int journal_entry_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    JournalEntryData *d = (JournalEntryData *)ACTOR_DATA(actor);

    if (message == 0x29) {
        journal_entry_fire(actor);
        return 1;
    }
    if (message == 0x88) {
        if (d->kind2_extra == data[0])
            *reply = 1;
        return 1;
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
