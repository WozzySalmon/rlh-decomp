/* journal_email_fire 0x102b00: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fires a journal-email entity: journal_add_email with three values of its data (verified: a tail call). */
#include "scriptent.h"
#include "script_actions.h"

void journal_email_fire(Actor *actor)
{
    JournalEmailData *d = (JournalEmailData *)ACTOR_DATA(actor);

    journal_add_email(d->value, d->id, d->kind0_extra);
}
