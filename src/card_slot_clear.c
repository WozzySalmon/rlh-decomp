/* card_slot_clear 0x1a0ad8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears one save slot record (verified: disassembly): the attribute half-word, the size and status words and the
 * 0x14-byte name. Returns the slot. */
#include "card.h"
#include "system.h"

CardSaveInfo *card_slot_clear(CardSaveInfo *slot)
{
    slot->attr = 0;
    slot->size = 0;
    slot->status = 0;
    memset(slot->name, 0, 0x14);
    return slot;
}
