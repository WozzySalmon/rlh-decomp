/* matanim.h: material animations (texture flips, UV scrolls, colour
 * scrolls) per world section, updated every tick. Offsets are from the
 * disassembly (verified) unless marked. */
#ifndef MATANIM_H
#define MATANIM_H
#include "rlh.h"
#include "world.h"
#include "actor.h"

#define MATANIM_SECTIONS 32
#define MATANIM_ENTRIES  16     /* per section and table */

/* A texture flip (0x54 bytes), table 0x2b8bf0: 16 per section. */
typedef struct MatanimFlip {
    void *texture;               /* +0x00 the texture whose raster is swapped; 0 = free entry */
    void *rasters[16];           /* +0x04 the frames (count of them used) */
    unsigned char count;         /* +0x44 frames */
    char pad_45[3];              /* +0x45 alignment */
    float period;                /* +0x48 updates per frame (modes 1) or between random flickers (2, 3), converted to an integer */
    char unknown_4c[4];          /* +0x4c copied with the entry by matanim_flip_add; no code sets or reads it
                                  * (verified) */
    unsigned char state;         /* +0x50 1 cycle, 2 wait for a random flicker, 3 flicker through the frames, 5-8 hold (counts up), 9 reset to frame 0 (inferred names, verified branches) */
    unsigned char index;         /* +0x51 current frame in state 3 */
    char pad_52[2];              /* +0x52 pads the entry to 0x54 bytes (inferred) */
} MatanimFlip;
extern MatanimFlip matanim_flips[MATANIM_SECTIONS][MATANIM_ENTRIES] AT(0x2b8bf0);

/* A UV scroll (0x1c bytes), table 0x2c7400: 16 per section. */
typedef struct MatanimUv {
    unsigned short mode;         /* +0x00 1 add, 2 subtract, else unused */
    char pad_02[2];              /* +0x02 alignment */
    float du, dv;                /* +0x04 / +0x08 per-move step */
    float u, v;                  /* +0x0c / +0x10 current offset, kept modulo 8 */
    unsigned short delay_min;    /* +0x14 0: moves every update; else the least wait between moves */
    unsigned short delay_range;  /* +0x16 random extra wait (0 none) */
    unsigned short countdown;    /* +0x18 the next wait; moves when update_counter divides by it (as written) */
    char pad_1a[2];              /* +0x1a pads the entry to 0x1c bytes (inferred) */
} MatanimUv;
extern MatanimUv matanim_uvs[MATANIM_SECTIONS][MATANIM_ENTRIES] AT(0x2c7400);

/* A colour scroll (0x20 bytes), table 0x2cac00: 16 per section. */
typedef struct MatanimRgb {
    unsigned short mode;         /* +0x00 1 add, 2 subtract, 3 follow a light's colour */
    char pad_02[2];              /* +0x02 alignment */
    float r, g, b;               /* +0x04 / +0x08 / +0x0c current colour, kept in 0..1 */
    float dr, dg, db;            /* +0x10 / +0x14 / +0x18 step per update */
    Actor *light;                /* +0x1c mode 3: the light actor (0 none) */
} MatanimRgb;
extern MatanimRgb matanim_rgbs[MATANIM_SECTIONS][MATANIM_ENTRIES] AT(0x2cac00);

/* Cleared by matanim_update each tick before the updates; role open (nothing in this batch reads it). */
extern int matanim_update_marker AT(0x40f96c);

void matanim_flip_update(void);   /* 0x14fbe0 */
void matanim_uv_update(void);     /* 0x151278 */
void matanim_rgb_update(void);    /* 0x1514b8 */
void matanim_update(void);   /* 0x1517f8 */
void matanim_game_init_noop(void);   /* 0x151270: empty (verified) */
void matanim_models(void);   /* 0x151240: white ambient, then material animation section 31 */

/* ---- The loader (matanim_load and its command handlers) ---- */

/* The slot table, 0x800 entries of 8 bytes at 0x2c33fc: a material's animation
 * slot (its index is kept in the material by the plugin). The bytes the
 * handlers use are verified; the rest open. */
typedef struct MatanimSlot {
    unsigned short used;         /* +0x00 0 while the slot is free and 1 once taken (verified: matanim_slot_alloc and the plugin's destructor at 0x1501d0 read and write it as a halfword) */
    char unknown_02;             /* +0x02 nothing reads or writes it (verified: by name) */
    unsigned char flip;          /* +0x03 index of the material's flip / UV entry in its section's tables; 0 none (verified) */
    unsigned char actor;         /* +0x04 index of its colour / actor entry (matanim_rgbs); 0 none (verified) */
    unsigned char option;        /* +0x05 byte set by matanim_cmd_set_slot_option_byte (verified; role open) */
    char section[2];             /* +0x06 its first byte is the world section the slot was allocated for (verified: matanim_slot_alloc stores its section argument there); the second byte is open */
} MatanimSlot;
extern MatanimSlot matanim_slots[0x800] AT(0x2c33fc);
extern int matanim_stream_offset AT_ABS(0x2c33f8);    /* read offset into the data being loaded; matanim_load clears it (verified) */
/* The matanim data is one record based at 0x2c33f8: some functions build that address once and add a field's offset
 * in a second addiu (verified: matanim_flip_entry_find_free, matanim_actor_entry_find_free). Its fields are the
 * globals above, which keep their names; a function that reaches one through the record casts
 * &matanim_stream_offset (the record's first word) to it. Folding the globals into it is open. */
typedef struct MatanimRecord {
    int stream_offset;                                  /* +0x0000 matanim_stream_offset */
    MatanimSlot slots[0x800];                           /* +0x0004 matanim_slots */
    char unknown_4004[4];                               /* +0x4004 between the slot and UV tables; nothing reads it
                                                         * (verified) */
    MatanimUv uvs[MATANIM_SECTIONS][MATANIM_ENTRIES];   /* +0x4008 matanim_uvs */
    MatanimRgb rgbs[MATANIM_SECTIONS][MATANIM_ENTRIES]; /* +0x7808 matanim_rgbs */
} MatanimRecord;
#define MATANIM_RECORD ((MatanimRecord *)&matanim_stream_offset)

/* The loader's state while it parses one texture's commands (verified
 * addresses, roles inferred from the handlers' names): the text overlay
 * drawn onto the texture, and the flip entry being built, which
 * matanim_flip_commit copies into the section's table. */
extern char *matanim_text AT_ABS(0x2cec00);      /* the overlay's string (menu memory); the original builds its address (matanim_text_draw reaches x, y, align and colour off it) */
extern int matanim_text_x AT_ABS(0x2cec04);
extern int matanim_text_y AT_ABS(0x2cec08);
extern int matanim_text_align AT_ABS(0x2cec0c);      /* 0: layout mode 6, else 4 */
extern int matanim_text_colour AT_ABS(0x2cec10);     /* its low byte becomes the current font */
extern MatanimFlip matanim_flip_builder AT(0x2cec18);   /* also holds the "text word" (period) and "option byte" (state) the command names call text settings */
extern char matanim_uv_builder[0x1c] AT(0x2cec70);      /* cleared per texture; role open */
extern char matanim_rgb_builder[0x1c] AT(0x2cec90);     /* cleared per texture; role open */

/* The search record matanim_find_material_by_texture hands its callbacks (verified: 0x150280). */
typedef struct MatanimSearch {
    char *name;                  /* +0x00 the texture name sought */
    int found;                   /* +0x04 set when a material matched */
    void *material;              /* +0x08 the material that matched */
} MatanimSearch;
void *matanim_material_match_texture_cb(void *material, MatanimSearch *search);   /* 0x150280: RpWorldForAllMaterials callback */
void *matanim_atomic_match_texture_cb(void *atomic, MatanimSearch *search);       /* 0x1502e8: RpClumpForAllAtomics callback */
void matanim_section_table_clear(int section);                                /* 0x14ff40 */
void matanim_section_table_release(int section);                              /* 0x14ff60 */

int matanim_get_slot_index(void *material);                                  /* 0x150240: -1 when none */
int matanim_slot_alloc(void *material, int section);                          /* 0x150078 */
int matanim_flip_add(MatanimFlip *entry, int section);                        /* 0x14fe80: 1 on success */
int matanim_flip_entry_find_free(int section);                                /* 0x1500d8 */
int matanim_actor_entry_find_free(int section);                               /* 0x150120 */
void matanim_stream_read_bytes(void *dst, void *stream, int count);          /* 0x150168 */
void *matanim_find_material_by_texture(char *name, int section);             /* 0x150320 */
void *matanim_find_or_load_texture(char *name);                              /* 0x14fff0 */
void matanim_cmd_add_flip_entry(void *material, int section, float frames);  /* 0x1503e8 */
void matanim_cmd_set_flip_texture(void *material, int which, int section, float texture);   /* 0x1504f0 */
void matanim_cmd_set_flip_time(void *material, int which, int section, float time);         /* 0x1505e0 */
void matanim_cmd_add_frame_texture(void *material, char *name);               /* 0x1506f8 */
void matanim_cmd_set_text_option_byte(void *material, float value);          /* 0x150768 */
void matanim_cmd_set_text_word(void *material, float value);                 /* 0x150788 */
void matanim_cmd_set_text_string(void *material, char *text);                /* 0x1507a0 */
void matanim_cmd_set_text_x(void *material, float x);                        /* 0x150838 */
void matanim_cmd_set_text_y(void *material, float y);                        /* 0x150850 */
void matanim_cmd_set_text_align(void *material, float align);                /* 0x150868 */
void matanim_cmd_set_text_colour(void *material, float colour);              /* 0x150880 */
void matanim_cmd_set_slot_option_byte(void *material, int section, float value);   /* 0x150898 */
float matanim_stream_read_u32(void *stream);        /* 0x150920: the export's name; it returns a float (verified: lwc1 of the 4 bytes read) */
int matanim_stream_read_f32(void *stream);          /* 0x150948: the export's name; it returns the int (verified: lw), the two names look swapped */
char *matanim_stream_read_string(void *stream);     /* 0x150970: a length-prefixed string in a zeroed menu buffer; 0 when empty */
void matanim_text_draw(void *material);              /* 0x150a00 */
void matanim_flip_commit(void *material, int section);   /* 0x150ab8 */
void matanim_cmd_add_actor_entry(void *material, int section, float count);        /* 0x150b10 */
void matanim_cmd_set_actor_entry_value(void *material, int index, int section, float value);   /* 0x150be0 */
void matanim_cmd_link_actor_entry(void *material, int section, float id);          /* 0x150d10 */
void matanim_load(char *stream, int section);        /* 0x150ea0 */
void matanim_section(int section);                   /* 0x151210 */

/* The level file's record of per-section material-animation data: its pointer at 0x4109c4 points at a record whose array of section data pointers is at +0x10 (verified: matanim_section; the record's rest open). */
typedef struct LevelMatanim {
    char unknown_00[0x10];       /* +0x00..+0x0f nothing reads them (verified: by name) */
    char *data[32];              /* +0x10 per section: the data matanim_load parses; 0 none (verified) */
} LevelMatanim;
extern LevelMatanim *level_matanim AT(0x4109c4);

void *RwTextureSetRaster(void *texture, void *raster);   /* 0x247dc8: returns the texture (RenderWare; verified: declared void, matanim_flip_update keeps its constant 2 in v0 where the original has v1) */

/* RenderWare calls the matanim engine code makes (addresses from the export; argument roles from the words). */
int RpMaterialRegisterPlugin(int size, int plugin_id, void *constructor, void *destructor, void *copy);   /* 0x21faf8: returns the plugin data's offset in a material, or -1 */
void *RwTexDictionaryGetCurrent(void);                          /* 0x247f58 */
void *RwTexDictionaryFindNamedTexture(void *dictionary, char *name);   /* 0x247e68 */
void *RwTexDictionaryAddTexture(void *dictionary, void *texture);      /* 0x247e10 */
void RwImageSetPath(char *path);                                /* 0x2452c0 */
void *RwTextureRead(char *name, char *mask);                    /* 0x247328 */
int matanim_set_slot_index(void *material, int index);          /* 0x150260: 1 on success, 0 when the plugin is not registered */
int matanim_plugin_register(void);                              /* 0x150200 */
void *matanim_slot_construct(void *material) AT_FN(0x1501b0);      /* the material plugin's constructor: sets its slot index to -1 (unnamed in the export, inside matanim_stream_read_bytes's range; verified from the words) */
void *matanim_slot_destruct(void *material) AT_FN(0x1501d0);       /* its destructor: marks the slot unused (unnamed likewise; verified from the words) */

#endif
