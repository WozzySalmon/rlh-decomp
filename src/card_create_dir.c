/* card_create_dir 0x1a0cf8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Makes the save directory `name` on `port` when it isn't in the card's directory list yet, then opens the file of
 * the same name in it for writing (mode 514) (verified: the words). Asserts that name is set (CMemCard.cpp line 91).
 * The make step is card_mkdir, then two calls through the card object's vtable (entries +0x30 and +0x20, each with
 * the name; the second also the port: roles inferred); each turns a negative result into -1. Returns the open
 * result, or the negative result of a failed step.
 * `result` is assigned in the branches (not initialised before the find call) so it stays in v0.
 */
#include "card.h"

/* Two vtable entries CardVtable leaves in its unknown_20 (inferred; both are called with the card object as `this`). */
typedef struct CardNameEntry { short adjust; short pad; int (*fn)(void *self, char *name); } CardNameEntry;
typedef struct CardNamePortEntry { short adjust; short pad; int (*fn)(void *self, char *name, int port); } CardNamePortEntry;
#define CARD_VENTRY_30(card) ((CardNameEntry *)((char *)(card)->vtable + 0x30))
#define CARD_VENTRY_20(card) ((CardNamePortEntry *)((char *)(card)->vtable + 0x20))

int card_create_dir(CardObject *card, char *name, int port)
{
    int index;
    int result;

    if (!name)
        __assert(memcard_source_file, 91, "_SaveGameName");
    index = -1;
    if (card_find_dir_entry_index(card, name, &index, port))
        result = 0;
    else {
        result = card_mkdir(card, name, port);
        result = result >= 0 ? CARD_VENTRY_30(card)->fn((char *)card + CARD_VENTRY_30(card)->adjust, name) : -1;
        result = result >= 0 ? CARD_VENTRY_20(card)->fn((char *)card + CARD_VENTRY_20(card)->adjust, name, port) : -1;
    }
    if (result >= 0)
        result = card_open_file(card, name, name, 514, port);
    return result;
}
