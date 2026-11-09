/* card_object_init 0x1aea08: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Initialises a card object (verified from the words): the base state, the derived vtable (0x3fa350) at +0xbf4, the eight save headers' size set to -1, saved_progress 2; returns the card. */
#include "card.h"

CardObject *card_object_init(CardObject *card)
{
    CardSaveHeader *header;
    int i;

    card_object_state_init(card);
    card->vtable = &card_derived_vtable;
    header = (CardSaveHeader *)((char *)card + CARD_HEADERS_OFFSET);
    for (i = 7; i != -1; i--, header++)
        header->size = -1;
    card->saved_progress = 2;
    return card;
}
