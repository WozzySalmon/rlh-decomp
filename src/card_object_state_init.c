/* card_object_state_init 0x1a0b18: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets up the card object's state (verified: disassembly), called by card_object_init: installs the base vtable, no
 * open file (handle and port -1), slot 0, clears the three 0x30-byte records at +0x49c (a save slot record and a word
 * set to 1 each: roles open; card_write_save_header_files reads the first one's name), 3 retries, clears the 16 save
 * slot records, zeroes the 8 status entries, and clears the two good-save counts and two corrupt-save counts.
 * Returns the card.
 * The three loops are `while (n--)` over pointers, each with its own counter: with one shared index or `for (i...)` the compiler counts down with `bgez` and recomputes addresses.
 */
#include "card.h"
#include "system.h"

/* CardObject.unknown_49c's records (inferred): a save slot record and a word. */
typedef struct CardIconSlot { CardSaveInfo info; int flag; int pad; } CardIconSlot;
#define CARD_ICON_SLOTS(card) ((CardIconSlot *)((char *)(card) + 0x49c))

CardObject *card_object_state_init(CardObject *card)
{
    CardIconSlot *icon;
    CardSaveInfo (*row)[8];
    CardSaveInfo *slot;
    CardStatus (*status_row)[4];
    CardStatus *status;
    int i, j, k, m;
    int n, q;

    card->vtable = &card_base_vtable;
    CARD_HANDLE(card) = -1;
    CARD_CURRENT_PORT(card) = -1;
    card->slot = 0;
    icon = CARD_ICON_SLOTS(card);
    i = 3;
    while (i--) {
        card_slot_clear(&icon->info);
        icon->flag = 1;
        icon++;
    }
    card->retries = 3;
    row = card->saves;
    k = 2;
    while (k--) {
        slot = *row;
        m = 8;
        while (m--) {
            card_slot_clear(slot);
            slot++;
        }
        row++;
    }
    status_row = card->status;
    n = 2;
    while (n--) {
        status = *status_row;
        q = 4;
        while (q--) {
            status->flags = 0;
            status->free_blocks = 0;
            status->type = 0;
            status->formatted = 0;
            status++;
        }
        status_row++;
    }
    memset(card->save_count, 0, 8);
    return card;
}
