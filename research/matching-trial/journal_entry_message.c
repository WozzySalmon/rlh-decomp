/* journal_entry_message 0x102b80: matching trial (MATCH, 2026-11-08). Message handler of the journal-entry entity:
 * 0x29 fires it; 0x88 answers whether the queried id equals the entity's id at +0x1ac; the rest are the shared script entity's. */
#include "gameplay.h"

void journal_entry_fire(Actor *actor);   /* 0x102b60 */

typedef struct { char pad[68]; int id; } JournalEntryData;   /* data block at actor+360 (0x168); id lands at +0x1ac */

int journal_entry_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    JournalEntryData *d = (JournalEntryData *)((char *)actor + 360);

    if (message == 0x29) {
        journal_entry_fire(actor);
        return 1;
    }
    if (message == 0x88) {
        if (d->id == data[0])
            *reply = 1;
        return 1;
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
