/* journal_entry_fire 0x102b60: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fires a journal-entry entity: journal_add_entry with six values of its data (verified: a tail call). */
#include "scriptent.h"
#include "journal.h"

void journal_entry_fire(Actor *actor)
{
    JournalEntryData *d = (JournalEntryData *)ACTOR_DATA(actor);

    journal_add_entry(d->kind, d->value, d->id, d->kind1_extra, d->kind2_extra, d->kind0_extra);
}
