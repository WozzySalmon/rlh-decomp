/* card.h: the memory-card object (a C++ object with a virtual table;
 * the global at 0x410258 is created on first use). Offsets from the
 * disassembly (verified); roles inferred from frontend-rules.md. */
#ifndef CARD_H
#define CARD_H
#include "rlh.h"

/* A virtual-table entry: how far to move `this`, then the function. */
typedef struct CardCountEntry { short adjust; short pad; int (*fn)(void *self, int arg); } CardCountEntry;
typedef struct CardInitEntry { short adjust; short pad; void (*fn)(void *self); } CardInitEntry;
typedef struct CardSaveEntry { short adjust; short pad; int (*fn)(void *self, char *name, int size, char *data, int a4); } CardSaveEntry;

typedef struct CardVtable {
    char unknown_00[0x10];
    CardCountEntry count;        /* +0x10 number of saves on the card (inferred; arg 0) */
    CardInitEntry init;          /* +0x18 first-use setup (inferred) */
    char unknown_20[0x20];
    CardSaveEntry save;          /* +0x40 writes a save file: name, size, data (inferred) */
} CardVtable;

typedef struct CardObject {
    char unknown_00[0xbf4];
    CardVtable *vtable;          /* +0xbf4 */
    char unknown_bf8[0x08];      /* +0xbf8 open */
    int saved_progress;          /* +0xc00 the highest save progress the directory scan found (verified: card_saved_progress) */
} CardObject;

extern CardObject *card_object AT(0x410258);
CardObject *card_create(void);                                    /* 0x1ae9e0 */
int card_saved_progress(CardObject *card);                        /* 0x1afee8: the highest save progress found (word at +0xc00; verified by the notes) */
char *card_dir_entry_name(CardObject *card, int index, int a2);   /* 0x1a1c20: a save's name in the card directory */

/* The card object, made on first use. */
static __inline__ CardObject *card_get(void)
{
    if (!card_object) {
        card_object = card_create();
        card_object->vtable->init.fn((char *)card_object + card_object->vtable->init.adjust);
    }
    return card_object;
}

#endif
