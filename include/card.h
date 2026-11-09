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

/* sceMcTable: one directory entry sceMcGetDir fills (0x40 bytes; Sony's layout, verified against the offsets card_list_save_dirs reads). */
typedef struct McTable {
    unsigned char create_pad, create_sec, create_min, create_hour, create_day, create_month;   /* +0x00 created (BCD from the card, JST) */
    unsigned short create_year;  /* +0x06 */
    unsigned char modify[8];     /* +0x08 modified */
    int size;                    /* +0x10 file size in bytes */
    unsigned short attr;         /* +0x14 attribute word */
    unsigned short reserve1;     /* +0x16 */
    int reserve2;                /* +0x18 */
    char pda[4];                 /* +0x1c */
    char name[32];               /* +0x20 entry name */
} McTable;

/* One save the scan found (0x28 bytes, 8 per port at card +0x8f4 + port * 0x140; verified from card_list_save_dirs). */
typedef struct CardSaveInfo {
    unsigned short attr;         /* +0x00 the save's attribute word (verified) */
    short pad_02;
    int size;                    /* +0x04 size of the save's data file; not set for a corrupt one (verified) */
    int status;                  /* +0x08 1 good, 3 corrupt (inferred) */
    char name[0x14];             /* +0x0c the directory name after the game code; "CORRUPT" for a corrupt one (verified) */
    unsigned short year;         /* +0x20 when it was saved, local time (verified) */
    unsigned char month, day, hour, minute, second;   /* +0x22..+0x26 */
    char pad_27;
} CardSaveInfo;

typedef struct CardObject {
    McTable dirs[10];            /* +0x000 sceMcGetDir's table for the game's directories (verified: card_list_save_dirs) */
    McTable contents[8];         /* +0x280 sceMcGetDir's table for one save's directory (verified) */
    char unknown_480[4];
    int save_count[2];           /* +0x484 per port: saves found that are good (verified) */
    int corrupt_count[2];        /* +0x48c per port: corrupt saves found (verified) */
    char unknown_494[4];
    int slot;                    /* +0x498 the slot card_get_status_flags reads (inferred) */
    char unknown_49c[0x454];
    int retries;                 /* +0x8f0 how many times card_refresh_status asks sceMcGetInfo (verified use) */
    CardSaveInfo saves[2][8];    /* +0x8f4 per port (0x140) and save (0x28) */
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
unsigned int card_get_status_flags_cached(CardObject *card, int port);           /* 0x1a15d0 (the export's name; used by the card screens' input, which compares it with card_get_status_flags's) */
int card_format(CardObject *card, int a1);                                      /* 0x1a1238: negative on failure (verified use: screen61_input) */
int card_delete_save_dir(CardObject *card, char *name, int a2);                 /* 0x1a0df0: deletes the save directory called name; nonzero on failure (inferred: screen59_input) */
int card_find_dir_entry_index(CardObject *card, char *name, int *index, int a3);   /* 0x1a1168: nonzero when the entry is found (inferred: screen58_input) */
int card_settings_load(CardObject *card, int index);                            /* 0x1afef0 (argument roles from screen58_input; open) */


/* card_list_save_dirs's strings and library calls (verified). */
extern char *card_region_prefix AT(0x410334);   /* points at "BA" */
extern char card_set_name[7] AT(0x350740);      /* "RLHSet": the save directory the listing skips (read as a global, so inferred to be changeable) */
extern char *card_game_code AT(0x410338);       /* points at "SLUS-20037" */
int card_list_save_dirs(CardObject *card, int port);   /* 0x1af178 */
int sceMcChdir(int port, int slot, const char *path, void *table);   /* Sony's */
int sceMcGetDir(int port, int slot, const char *path, int mode, int max, void *table);   /* Sony's */
void scf_clock_jst_to_local(unsigned char *clock);   /* 0x1f12d8: converts an 8-byte BCD clock (second, minute, hour, 0, day, month, year-2000 at +1..+7) from JST in place (inferred) */
unsigned int strlen(const char *s);                  /* 0x28e2c0 */

#endif
