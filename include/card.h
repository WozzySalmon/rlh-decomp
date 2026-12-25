/* card.h: the memory-card object (a C++ object with a virtual table;
 * the global at 0x410258 is created on first use). Offsets from the
 * disassembly (verified); roles inferred from frontend-rules.md. */
#ifndef CARD_H
#define CARD_H
#include "rlh.h"
#include "cxx_rtti.h"

/* A virtual-table entry: how far to move `this`, then the function. */
typedef struct CardCountEntry { short adjust; short pad; int (*fn)(void *self, int arg); } CardCountEntry;
/* fn returns a value (inferred, 2026-11-21: save_card_name and save_game_to_memory match with it; the installed
 * card_sync_retry sets no v0, and every caller ignores the result). */
typedef struct CardInitEntry { short adjust; short pad; int (*fn)(void *self); } CardInitEntry;
typedef struct CardSaveEntry { short adjust; short pad; int (*fn)(void *self, char *name, int size, char *data, int a4); } CardSaveEntry;

typedef struct CardClustersEntry { short adjust; short pad; int (*fn)(void *self); } CardClustersEntry;

typedef struct CardVtable {
    char type_info_entry[0x08];  /* +0x00 the class's type_info entry (verified: the ELF's tables hold 0x1a2958 and
                                  * 0x1b0168, the two type_info functions) */
    CardSaveEntry name_copy;     /* +0x08 copies a save's name into a buffer
                                  * (verified use: card_build_save_slot_list) */
    CardCountEntry count;        /* +0x10 number of saves on the card (inferred; arg 0) */
    CardInitEntry init;          /* +0x18 first-use setup (inferred) */
    char write_header_files_entry[0x08];   /* +0x20 card_write_save_header_files (verified: both tables hold 0x1a2618) */
    CardClustersEntry save_clusters;   /* +0x28 how many clusters a save takes: card_save_clusters, 200 (verified: card_pad fills a
                                  * save up to it, card_build_save_slot_list divides the free space by it) */
    char delete_marked_entry[0x08];   /* +0x30 card_delete_marked_entries; pure virtual in the base table (verified:
                                       * 0x1aeb70 in the derived table) */
    CardSaveEntry load;          /* +0x38 reads a save file: name, size, data (inferred: screen58_input) */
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

/* What a save's record says about it. An enum (verified: card_list_save_dirs' code comes out only when the word's type is not
 * int); the names are inferred: the scan sets 1 and 3, card_delete_save_dir 3 then 2. */
typedef enum CardSaveState { CARD_SAVE_NONE, CARD_SAVE_GOOD, CARD_SAVE_DELETED, CARD_SAVE_CORRUPT } CardSaveState;

/* One save the scan found (0x28 bytes, 8 per port at card +0x8f4 + port * 0x140; verified from card_list_save_dirs). */
typedef struct CardSaveInfo {
    unsigned short attr;         /* +0x00 the save's attribute word (verified) */
    short pad_02;
    int size;                    /* +0x04 size of the save's data file; not set for a corrupt one (verified) */
    CardSaveState status;        /* +0x08 1 good, 2 deleted, 3 corrupt (inferred) */
    char name[0x14];             /* +0x0c the directory name after the game code; "CORRUPT" for a corrupt one (verified) */
    unsigned short year;         /* +0x20 when it was saved, local time (verified) */
    unsigned char month, day, hour, minute, second;   /* +0x22..+0x26 */
    char pad_27;
} CardSaveInfo;

/* One of the three 0x30-byte icon records at card +0x49c: a save slot record, a word and the view.icn data pointer
 * (the stride and the offsets are verified: card_object_state_init clears three of them, card_icon_load fills the
 * first one's name, size and data pointer). */
typedef struct CardIconSlot {
    CardSaveInfo info;           /* +0x00 the slot's words: size at +0x04, name at +0x0c (verified use) */
    int flag;                    /* +0x28 set to 1 by card_object_state_init (verified store; role open) */
    char *icon_data;             /* +0x2c the address of the view.icn bytes card_icon_load read; their size goes in
                                  * info.size (verified: card_write_save_header_files writes the file from both) */
} CardIconSlot;

typedef struct CardObject {
    McTable dirs[10];            /* +0x000 sceMcGetDir's table for the game's directories (verified: card_list_save_dirs) */
    McTable contents[8];         /* +0x280 sceMcGetDir's table for one save's directory (verified) */
    int handle;                  /* +0x480 the open file's handle, -1 when none (verified: card_open_file,
                                  * card_close_handle_retry) */
    int save_count[2];           /* +0x484 per port: saves found that are good (verified) */
    int corrupt_count[2];        /* +0x48c per port: corrupt saves found (verified) */
    int current_port;            /* +0x494 the port of the open file, -1 when none (verified: card_open_file stores it,
                                  * card_read_file / card_write_file_chunked assert it is not negative) */
    int slot;                    /* +0x498 the slot card_get_status_flags reads (inferred) */
    CardIconSlot icons[3];       /* +0x49c the three icon records card_object_state_init clears (see the type) */
    char icon_sys[0x3c4];        /* +0x52c the disc's icon.sys, 964 bytes: the title at +0xc0 and two of its
                                  * file names at +0x144 and +0x184 (verified: card_icon_load) */
    int retries;                 /* +0x8f0 how many times card_refresh_status asks sceMcGetInfo (verified use) */
    CardSaveInfo saves[2][8];    /* +0x8f4 per port (0x140) and save (0x28) */
    CardStatus status[2][4];     /* +0xb74 per port (0x40) and slot (0x10); the table's extent is inferred, ports and slots are bounded by card_port_count / card_slot_count */
    CardVtable *vtable;          /* +0xbf4 */
    char unknown_bf8[0x08];      /* +0xbf8 nothing in the game's code touches it (inferred: no use by name or cast
                                  * found) */
    int saved_progress;          /* +0xc00 the highest save progress the directory scan found (verified: card_saved_progress) */
} CardObject;

extern CardObject *card_object AT(0x410258);
CardObject *card_create(void);                                    /* 0x1ae9e0 */
CardObject *card_object_init(CardObject *card);                   /* 0x1aea08: card_object_state_init, the derived vtable, the eight save headers' size set to -1, saved_progress 2; returns the card (verified: disassembly) */
int card_delete_save_dir_entry(CardObject *card, char *name, int a2);   /* 0x1aed10: a jump to card_delete_save_dir with the same arguments (verified) */
int card_latest_save(CardObject *card, int count);                 /* 0x1b0098: the index of the newest of the first count saves of port 0 (verified: card_latest_save.c) */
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
int card_get_status_result(CardObject *card, int port);                    /* 0x1a1550: refreshes the status and returns the word at card +0xb78 + slot * 0x10 + port * 0x40 (verified: the words; the slot is the card's +0x498) */
unsigned int card_get_status_flags_cached(CardObject *card, int port);           /* 0x1a15d0 (the export's name; used by the card screens' input, which compares it with card_get_status_flags's) */
int card_format(CardObject *card, int a1);                                      /* 0x1a1238: negative on failure (verified use: screen61_input) */
int card_delete_save_dir(CardObject *card, char *name, int a2);                 /* 0x1a0df0: deletes the save directory called name; nonzero on failure (inferred: screen59_input) */
int card_find_dir_entry_index(CardObject *card, char *name, int *index, int a3);   /* 0x1a1168: nonzero when the entry is found (inferred: screen58_input) */
int card_settings_load(CardObject *card, int index);                            /* 0x1afef0 (argument roles from screen58_input; open) */

/* ---- the settings a save keeps (batch 11 of the matching run) ---- */
/* The 28-byte settings record the card object keeps per save, at card +0xc10 + save * 0x28 (stride and fields verified: card_settings_load, card_settings_store). */
typedef struct CardSettings {
    int brightness;              /* +0x00 the display brightness, 78 to 178 (verified: stored to brightness) */
    int sound_mode;              /* +0x04 sound_set_output_mode's argument (inferred) */
    int volume;                  /* +0x08 0 to 10; applied as volume / 10.0 by sound_set_master (verified) */
    int scheme;                  /* +0x0c the control scheme, kept as a byte at pad port 0 +0x1c0 (verified: stored as a word, loaded as a byte; role inferred) */
    int vibration;               /* +0x10 the word at pad port 0 +0x1c4, vibration_off (verified; its sense is inferred) */
    int arm_toggle;              /* +0x14 player_arm_toggle, stored as 0 or 1 (verified) */
    int subtitles;               /* +0x18 subtitles on, the word at 0x40fd04, stored as 0 or 1 (verified:
                                  * brightness_apply and movie_decode_loop draw subtitles while it is set) */
} CardSettings;
#define CARD_SETTINGS_OFFSET 0xc10   /* where the first save's record is in the card object */
#define CARD_SETTINGS_STRIDE 0x28    /* record to record (the records are padded to 0x28) */
extern int subtitles_on AT(0x40fd04);   /* nonzero with subtitles on; screen 5 sets it and a save keeps it (verified: brightness_apply, movie_decode_loop) */
int sound_set_output_mode(int mode);          /* 0x15ea90 (one argument seen at the call sites; return unused; inferred) */
int card_settings_store(CardObject *card, CardSettings *out);   /* 0x1afff8: fills out from the live settings; the card is not used (verified from the words; card_write passes its card object) */
int sceScfGetDateNotation(void);   /* 0x1f0e38: Sony's; the console's date order: 0 year/month/day, 1 month/day/year, else day/month/year (verified: card_save_entry_label) */
int sceScfGetTimeNotation(void);   /* 0x1f0f08: Sony's; 0 the 24-hour clock, else 12-hour (verified: card_save_entry_label) */
int card_save_entry_label(CardObject *card, char *text, int unused, int index, int port);   /* 0x1aed40: the save list's row text for save `index` of `port`; -1 past the count or for a status 2 entry, else 0 (vtable slot 0xc of 0x3fa350) */

/* ---- the card file routines card_read_save_file, card_write and card_pad use (batch 11 of the matching run; arguments inferred from the call sites) ---- */
extern char card_data_name[5] AT_ABS(0x410380);                   /* "Data": the name of a save's data file (verified: its bytes) */
extern char card_filler_name[7] AT_ABS(0x410388);                 /* "Filler": the name of the padding file (verified: its bytes) */
int card_create_dir(CardObject *card, char *name, int port);     /* 0x1a0cf8: makes the save directory `name`; negative on failure (inferred) */
int card_close_handle_retry(CardObject *card);                   /* 0x1a0c70: closes the open file (card->handle), retrying; returns sceMcClose's last result (verified: disassembly) */
int card_find_entry_value_by_name(CardObject *card, char *name, int port);   /* 0x1a1c78: the size of port's save called name (word at saves[port][i].size), -1 if none (inferred) */
int card_open_file(CardObject *card, char *dir_name, char *file_name, int mode, int port);   /* 0x1a1ec8: opens file_name in the save directory dir_name; mode 1 read, 514 write/create (inferred); negative on failure */
int card_mkdir(CardObject *card, char *name, int port);   /* 0x1a1da8: makes the save directory BA + game code + name on the port's card (cited by the port as the save's directory); returns sceMcMkdir's result, or -1 when the card isn't ready (flag 4 clear) (inferred: disassembly) */
int card_read_file(CardObject *card, void *buffer, int size);    /* 0x1a2058: reads from the open file; returns the byte count or negative (inferred) */
int card_write_file_chunked(CardObject *card, void *data, int size);   /* 0x1a2350: writes to the open file; returns the byte count or negative (inferred) */
int card_read_save_file(CardObject *card, char *name, int max_size, char *buffer, int port);   /* 0x1af800: reads the data file of the save called name into buffer; 0, -1 not found or can't open, -99 larger than max_size, -5 short read */

/* The 40-byte header file a save starts with: card_write builds it, card_scan reads it into the card object at +0xc04 + save * 0x28 (verified: both write the same layout). */
typedef struct CardSaveHeader {
    int size;                    /* +0x00 the data file's size in bytes (card_write's argument; -1 before a read; verified) */
    int version;                 /* +0x04 10 (verified: card_write stores the constant) */
    int level;                   /* +0x08 the game state number at the save; card_scan looks its journal chapter up in game_state_table (verified) */
    CardSettings settings;       /* +0x0c the settings card_settings_store fills (verified) */
} CardSaveHeader;
#define CARD_HEADERS_OFFSET 0xc04    /* where card_scan keeps each save's header in the card object (verified) */
int card_delete_marked_entries(CardObject *card, int port);    /* 0x1aea70: deletes the port's entries marked bad (inferred); returns how many marked ones are left (verified) */
int card_icon_load(CardObject *card, char *title);   /* 0x1aeb70: reads drivers/icon.sys (964 bytes, into card->icon_sys) and, when that opened, converts the title to Shift-JIS at icon_sys + 0xc0; then reads drivers/view.icn (at most 0x14000 bytes) into card_icon_data, and names three icon-file fields "view.icn"; 0, or -1 for a short read, an unopened view.icn or a too large one (verified: disassembly) */
extern char card_icon_data[0x14000] AT_ABS(0x43d950);   /* the view.icn icon file's bytes (verified: the address and size limit) */
int card_scan(CardObject *card);   /* 0x1aef78: reads every save's header file on port 0 into the card object; returns how many were good (inferred) */
int card_pad(CardObject *card, char *name, int port);   /* 0x1af8e0: pads the save `name` with a filler file of 0xff bytes until it takes card_save_clusters; 0 or the last result (inferred) */
int card_write(CardObject *card, char *name, int size, char *data, int port);   /* 0x1afbf8: writes the save `name`: its directory, the 40-byte header file, the data file, then pads; the data bytes written, or a negative error (inferred) */
int card_status_has_bit_0x100(CardObject *card, int port);   /* 0x1a1d88: card_get_status_flags(card, port) & 0x100 (verified: disassembly) */
void card_startup_check(CardObject *card);   /* 0x1afd88: at start-up, builds the save list when a card with saves is present (inferred); the argument's only use is resetting its saved progress to 2 (verified) */
int card_save_clusters(CardObject *card) AT_FN(0x1af7f8);   /* the table's entry at +0x28: 200, the clusters every save takes (no export entry; written in card_list_save_dirs.c) */
int card_base_save_entry_label(CardObject *card, char *text, int unused, int index, int port) AT_FN(0x1a15c8);   /* the base class's version of card_save_entry_label: always -1 (its table's entry at +0x08; no export entry; written in card_get_status_result.c) */
CardSaveInfo *card_slot_clear(CardSaveInfo *slot);   /* 0x1a0ad8: zeroes a save slot record's attribute, size, status and 0x14-byte name; returns the slot (verified: disassembly) */
CardObject *card_object_state_init(CardObject *card);   /* 0x1a0b18: the card object's state: base vtable, no open file, the slot records cleared, 3 retries, status and counts zeroed; returns the card (verified: disassembly) */
extern CardVtable card_derived_vtable AT(0x3fa350);   /* the vtable card_object_init installs at +0xbf4: the derived class's, the one card_save_entry_label is slot 0xc of (verified: the address stored)  */
extern CardVtable card_base_vtable AT(0x3f9688);   /* the vtable card_object_state_init installs first: 8-byte entries (adjust, pad, function) from 0x3f9688 to 0x3f96d0 (verified: its bytes); the derived class's replaces it (inferred) */
int card_save_dir_used_clusters(CardObject *card, char *name, int port);   /* 0x1a12d0: clusters the save directory `name` uses on the port (inferred from card_pad) */
int sceMcFormat(int port, int slot);   /* 0x1f2170: Sony's; formats the card, asynchronous (card_format) */
int sceMcDelete(int port, int slot, const char *path);   /* 0x1f2238: Sony's; deletes a file or an empty directory, asynchronous (card_delete_save_dir) */
int sceMcSeek(int fd, int offset, int origin);   /* Sony's */
int sceMcInit(void);   /* 0x1f1320: Sony's; binds the memory-card server, returns its version or a negative error (card_sync_retry calls it with no arguments; inferred) */
int sceMcMkdir(int port, int slot, const char *path);   /* 0x1f1618: Sony's; the asynchronous make-directory call (card_mkdir) */
int sceMcOpen(int port, int slot, const char *path, int mode);   /* 0x1f14e0: Sony's; opens a file, returns the handle (card_open_file) */
int sceMcRead(int fd, void *buffer, int size);   /* 0x1f1870: Sony's (card_read_file) */
int sceMcWrite(int fd, const void *buffer, int size);   /* 0x1f1990: Sony's (card_write_file_chunked) */
int sceMcFlush(int fd);   /* 0x1f2360: Sony's (card_write_file_chunked) */
int sceMcClose(int fd);   /* 0x1f1650: Sony's (card_create_and_write_file) */
int card_create_and_write_file(CardObject *card, int port, int slot, char *name, void *data, int size);   /* 0x1a2788: creates the file `name` in the current directory (mode 0x200), writes size bytes of data, closes it, retrying each call; returns the last result, negative on failure (inferred: disassembly) */
int card_write_save_header_files(CardObject *card, char *dir_name, int port);   /* 0x1a2618: makes the card's current directory the save's, then writes the icon.sys file (964 bytes from card->icon_sys) and the second file from card->icons[0] (inferred: disassembly); 0 or the failing result, -1 when the card isn't ready */

/* card_list_save_dirs's strings and library calls (verified). */
extern char *card_region_prefix AT(0x410334);   /* points at "BA" */
extern char card_set_name[20] AT_ABS(0x350740);  /* "RLHSet": the save directory the listing skips (more than 8 bytes: verified, the code builds its address; the next data is at +0x18) */
extern char *card_game_code AT(0x410338);       /* points at "SLUS-20037" */
int card_list_save_dirs(CardObject *card, int port);   /* 0x1af178 */
int card_base_list_save_dirs(CardObject *card, int port) AT_FN(0x1a1648);   /* the base class's version, which only its table points at (+0x10; the export has no entry; written in card_get_status_flags_cached.c) */
int sceMcChdir(int port, int slot, const char *path, void *table);   /* Sony's */
int sceMcGetDir(int port, int slot, const char *path, int mode, int max, void *table);   /* Sony's */
void scf_clock_jst_to_local(unsigned char *clock);   /* 0x1f12d8: converts an 8-byte BCD clock (second, minute, hour, 0, day, month, year-2000 at +1..+7) from JST in place (inferred) */

/* The memory-card classes' type-information functions (g++ 2.x's __tf8CMemCard and __tf11CRLHMemCard; no export
 * entry, nothing calls them directly: the run-time type code reaches them through the classes' tables). Each builds
 * its class's record on first use and returns it (verified from the words). */
CxxTypeInfo *cmemcard_type_info(void) AT_FN(0x1a2958);        /* written in card_create_and_write_file.c */
CxxSiTypeInfo *crlhmemcard_type_info(void) AT_FN(0x1b0168);   /* written in card_latest_save.c */
extern CxxTypeInfo cmemcard_type_info_record AT(0x411468);        /* CMemCard's record (verified: CRLHMemCard's names it as its base); card_create_and_write_file.c owns it gp-relative */
extern CxxSiTypeInfo crlhmemcard_type_info_record AT(0x5236a8);   /* CRLHMemCard's record (verified) */

/* The card library's calls as the card class makes them: tried card->retries times, each finished with sceMcSync, whose
 * answer is the result. Inline functions of the original's (inferred: card_list_save_dirs' words come out only with the
 * arguments worked out the way this compiler does for an inline call; the same loops are in card_save_dir_used_clusters). */
static __inline__ int card_change_dir(CardObject *card, int port, int slot, char *path)
{
    int result = -1;
    int tries = card->retries;

    do {
        result = sceMcChdir(port, slot, path, 0);
        if (result >= 0)
            sceMcSync(0, 0, &result);
        tries--;
    } while (result < 0 && tries != 0);
    return result;
}

/* How many entries went into table, or a negative error. */
static __inline__ int card_list_dir(CardObject *card, int port, int slot, char *path, int max, McTable *table)
{
    int result = -1;
    int tries = card->retries;

    do {
        result = sceMcGetDir(port, slot, path, 0, max, table);
        if (result >= 0)
            sceMcSync(0, 0, &result);
        tries--;
    } while (result < 0 && tries != 0);
    return result;
}

static __inline__ int card_delete_file(CardObject *card, int port, int slot, char *path)
{
    int result = -1;
    int tries = card->retries;

    do {
        result = sceMcDelete(port, slot, path);
        if (result >= 0)
            sceMcSync(0, 0, &result);
        tries--;
    } while (result < 0 && tries != 0);
    return result;
}

/* A clock's bytes are binary-coded decimal: a digit in each half. */
static __inline__ unsigned char to_bcd(int v)
{
    return ((v / 10) << 4) + (v % 10);
}

static __inline__ int from_bcd(int b)
{
    return b / 16 * 10 + b % 16;
}

#endif
