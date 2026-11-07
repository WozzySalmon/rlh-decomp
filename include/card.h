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

/* One slot's entry in the table at card object +0xb74 (port * 0x40 + slot * 0x10): flags, then what sceMcGetInfo filled. */
typedef struct CardStatus {
    unsigned int flags;          /* +0x00 status flag bits card_refresh_status builds (verified) */
    int free_blocks;             /* +0x04 sceMcGetInfo's free-blocks result (inferred) */
    int type;                    /* +0x08 sceMcGetInfo's card type: 1 PS1, 2 PS2, 3 PocketStation, 0 none (inferred) */
    int formatted;               /* +0x0c sceMcGetInfo's format result: 1 formatted (inferred) */
} CardStatus;

typedef struct CardObject {
    char unknown_00[0x498];
    int slot;                    /* +0x498 the slot card_get_status_flags reads (inferred) */
    char unknown_49c[0x454];
    int retries;                 /* +0x8f0 how many times card_refresh_status asks sceMcGetInfo (verified use) */
    char unknown_8f4[0x280];
    CardStatus status[2][4];     /* +0xb74 per port (0x40) and slot (0x10); the table's extent is inferred, ports and slots are bounded by card_port_count / card_slot_count */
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

/* The memory-card object's port and slot counts (verified: loop bounds of card_refresh_status), and its table of status entries. */
extern int card_port_count AT(0x41033c);
extern int card_slot_count AT(0x410340);
/* Strings of the source's assertion on the port index (verified: addresses; the file is CMemCard.cpp). */
extern char memcard_source_file[] AT(0x3f95c0);
extern char memcard_port_assertion[] AT(0x3f9608);
void __assert(const char *file, int line, const char *expression);   /* 0x289a90 */
int sceMcGetInfo(int port, int slot, int *type, int *free_blocks, int *format);   /* 0x1f1cb8 */
int sceMcSync(int mode, int *cmd, int *result);                                  /* 0x1f1b80 */
void card_refresh_status(CardObject *card);                                      /* 0x1a2158 */
unsigned int card_get_status_flags(CardObject *card, int port);                  /* 0x1a14d8 */

#endif
