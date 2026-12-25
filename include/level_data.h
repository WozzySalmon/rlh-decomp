/* level_data.h: loading a level's data file (level_data_load, level_world_load, level_data_read_to_buffer) and the
 * static constructor tables the game runs at start (crt_run_global_ctors, crt_run_global_dtors). Offsets are
 * from the disassembly (verified) unless marked. */
#ifndef LEVEL_DATA_H
#define LEVEL_DATA_H
#include "rlh.h"
#include "stream.h"
#include "save.h"
#include "system.h"
#include "path.h"
#include "text.h"
#include "effect.h"
#include "sound.h"
#include "inventory.h"
#include "anim_frames.h"
#include "matanim.h"
#include "timer.h"
#include "trigger.h"
#include "file.h"
#include "light.h"
#include "grid.h"
#include "camera.h"
#include "collision.h"

/* The level data file's header, loaded whole into a tracked block (level_data_load; offsets verified from the
 * relocation code). Pointer fields hold file offsets until level_data_load adds the block's address. */
/* The tables' types: each is a pointer to a type of its own (verified: level_data_load matches only so; it loads the
 * six before it stores any, which GCC does only when none could be another's). */
typedef struct ActorDeclaration ActorDeclaration;   /* below */
typedef struct LevelTable20 LevelTable20;           /* open */
typedef struct ItemTemplate ItemTemplate;           /* inventory.h: 0x100 bytes */

typedef struct LevelHeader {
    int magic;                   /* +0x00 "HOG\0" (verified: all 48 level files on the disc; nothing reads it) */
    int archive_size;            /* +0x04 the whole level file's bytes (verified: equals the file's length in all 48;
                                  * nothing reads it) */
    int version;                 /* +0x08 2 in every level file (inferred: the format's version; nothing reads it) */
    int header_size;             /* +0x0c bytes of the header block, which level_data_load reads whole; not the file's
                                  * size (verified) */
    char unknown_10[0x04];       /* +0x10 0 in every level file; nothing reads it (verified) */
    int largest_chunk;           /* +0x14 the largest chunk, checked against the stream buffer by level_data_check_buffer_size (verified use; role inferred) */
    ActorDeclaration *decl_table;   /* +0x18 -> decl_table (relocated; verified) */
    int actor_decl_count;        /* +0x1c -> actor_decl_count (verified) */
    LevelTable20 *table_20;      /* +0x20 -> level_table_20 (relocated; role open) */
    int table_20_count;          /* +0x24 -> level_table_20_count (verified copy; role open) */
    Region *region_table;          /* +0x28 -> region_table (relocated) */
    int region_count;            /* +0x2c 512 in every level file, the region table's entries; the loader's loop has
                                  * its own 512 (inferred) */
    char *path_points;           /* +0x30 -> path_points (relocated) */
    int path_point_count;        /* +0x34 how many 0x30-byte path points (verified: the table's size in all 48 level
                                  * files; nothing reads it) */
    Font *font_table;            /* +0x38 -> font_table (relocated) */
    int font_word;               /* +0x3c -> level_font_word (copied; role open) */
    char unknown_40[0x08];       /* +0x40 an offset and a count of 0 (+0x44) in every level file; not relocated,
                                  * nothing reads them (verified) */
    int spline_table;            /* +0x48 offset of camera_spline_table; 0 none (verified) */
    int spline_count;            /* +0x4c 512 in every level file, the spline table's entries; the loader's loop has
                                  * its own 512 (inferred) */
    void *table_50;              /* +0x50 -> level_table_50 (relocated; role open) */
    int table_50_count;          /* +0x54 0 in every level file (inferred: the count of +0x50's table) */
    int layer_sizes;             /* +0x58 relocated when nonzero: the level's memory layer sizes, for
                                  * mem_layers_reset_for_level (verified) */
    int texture_file;          /* +0x5c the texture dictionary's file name; relocated when nonzero (verified) */
    int sound_bank_name;       /* +0x60 the level's sound bank; relocated when nonzero (verified) */
    int model_offset;            /* +0x64 offset of the model records; relocated by level_data_load (verified) */
    int model_count;             /* +0x68 (verified) */
    int model_largest_chunk;     /* +0x6c the largest model chunk's bytes (verified: the records' maximum in all 48
                                  * level files; nothing reads it) */
    int bitmap_offset;           /* +0x70 (verified) */
    int bitmap_count;            /* +0x74 (verified) */
    int bitmap_largest_chunk;    /* +0x78 the third word of the bitmap records' offset and count: their largest chunk;
                                  * 0 in every level file (inferred) */
    int section_offset;          /* +0x7c (verified) */
    int section_count;           /* +0x80 (verified) */
    int section_largest_chunk;   /* +0x84 the largest section chunk's bytes (verified on the disc for 47 of 48; nothing
                                  * reads it) */
    int anim_offset;             /* +0x88 (verified) */
    int anim_count;              /* +0x8c (verified) */
    int anim_largest_chunk;      /* +0x90 the largest animation chunk's bytes (verified on the disc for 47 of 48;
                                  * nothing reads it) */
    int effect_offset;           /* +0x94 (verified) */
    int effect_count;            /* +0x98 (verified) */
    int effect_largest_chunk;    /* +0x9c the largest effect chunk's bytes (verified on the disc for 44 of 48; nothing
                                  * reads it) */
    int movie_offset;            /* +0xa0 (verified) */
    int movie_count;             /* +0xa4 (verified) */
    int lip_offset;              /* +0xa8 (verified) */
    int lip_count;               /* +0xac (verified) */
    int text_offset;             /* +0xb0 (verified) */
    int text_count;              /* +0xb4 (verified) */
    int table_b8_offset;         /* +0xb8 (verified) */
    int table_b8_count;          /* +0xbc (verified) */
    int sound_offset;            /* +0xc0 (verified) */
    int sound_count;             /* +0xc4 (verified) */
    int sound_bank_offset;       /* +0xc8 (verified) */
    int sound_bank_count;        /* +0xcc (verified) */
    int table_d0_offset;         /* +0xd0 (verified) */
    int table_d0_count;          /* +0xd4 (verified) */
    unsigned int item_template_count : 16;   /* +0xd8 the low half of a word (verified: loaded as one, level_data_load) */
    unsigned int pad_da : 16;    /* +0xda the upper half of the template count's word; 0 in every level file (verified) */
    ItemTemplate *item_templates;   /* +0xdc offset of the item templates (verified) */
    int matanim_offset;          /* +0xe0 (verified) */
    char unknown_e4[0x04];       /* +0xe4 0 in most level files, 1 or 4 in five; nothing reads it (verified) */
    int table_e8_offset;         /* +0xe8 relocated; a table of 0xb0-byte records nothing reads (verified) */
    int table_e8_count;          /* +0xec how many records +0xe8's table has (inferred: the disc's data) */
    int creature_data_offset;    /* +0xf0 relocated; passed to creature_level_data_hook, which is empty (verified; name
                                  * from the hook) */
    int creature_data_count;     /* +0xf4 the hook's second argument; 0 in every level file (inferred: a count) */
    int paths_offset;            /* +0xf8 offset of the paths block; paths_load takes it (verified) */
    int paths_count;             /* +0xfc (verified) */
    int table_100_offset;        /* +0x100 relocated, kept in level_header_100; nothing reads it (verified: by name).
                                  * 81 words of -1 in the files looked at */
    int table_100_count;         /* +0x104 81 in every level file (inferred: the count of +0x100's words) */
    int triggers_offset;         /* +0x108 (verified) */
    int triggers_count;          /* +0x10c (verified) */
} LevelHeader;

/* The read position in the level data file, in bytes; level_set_load_flag (0x1ea1d8, which lives in the file
 * that owns it gp-relative) sets it and level_data_read_to_buffer advances it (verified). */
extern int level_data_offset AT(0x410a18);

/* The level file's globals. The original keeps most of them gp-relative in the file that owns them (OWN there); other
 * files and level_data_load reach some by address. Each table's pointer and count are separate words (verified).
 * Roles of the ones marked open are unknown. */
extern LevelHeader *level_header AT(0x41098c);   /* the loaded header block (verified) */
extern void *level_header_100 AT(0x410988);      /* header +0x100 relocated (verified; role open) */
extern int level_file AT(0x410a10);              /* the open level file; -1 when closed (verified: level_world_release closes it) */
typedef struct LevelRecord {                     /* the 0x3c-byte records most of the tables hold (verified); pointers inside are file offsets until relocated */
    int word[15];
} LevelRecord;
extern LevelRecord *level_bitmap_records AT(0x410994);   /* header +0x70: bitmap slot records (verified) */
extern int level_bitmap_count AT(0x4109cc);
extern LevelRecord *level_model_records AT(0x410998);    /* header +0x64: model records (verified) */
extern int level_model_count AT(0x4109c8);
extern LevelRecord *level_section_records AT(0x41099c);  /* header +0x7c: world section records (verified) */
extern int level_section_count AT(0x4109d0);
extern LevelRecord *level_anim_records AT(0x4109a0);     /* header +0x88: animation clip records (verified) */
extern int level_anim_count AT(0x4109d4);
extern LevelRecord *movie_records AT(0x4109a4);          /* header +0xa0: records whose word 2 indexes movie_names (verified) */
extern int movie_record_count AT(0x4109d8);
extern LevelRecord *level_table_b8 AT(0x4109b0);         /* header +0xb8 (verified; role open) */
extern int level_table_b8_count AT(0x4109e4);
extern int sound_bank_count AT(0x4109f0);                /* header +0xcc: records at sound_bank (verified) */
extern LevelRecord *level_table_d0 AT(0x4109c0);         /* header +0xd0 (verified; role open) */
extern int level_table_d0_count AT(0x4109f4);
extern void *level_table_50 AT(0x4109fc);                /* header +0x50 (verified; role open) */
extern LevelTable20 *level_table_20 AT(0x410948);                /* header +0x20 (verified; role open) */
extern int level_table_20_count AT(0x41094c);            /* header +0x24 (verified; role open) */
extern int level_font_word AT(0x41040c);                 /* header +0x3c (verified; role open) */
extern ActorDeclaration *decl_table AT(0x41014c);   /* header +0x18: the level's actor declarations (the export names it) */

/* One actor declaration of decl_table, 0x130 bytes (the fields the spawners read; verified from
 * actor_spawn_from_record and actor_spawn_level_declarations, the rest open). Its bytes from +0x30 to the end are
 * the 0x100-byte kind data template actor_create copies to the actor's data block (+0x168): the spawner passes
 * that address and actor_init copies 0x100 bytes from it (verified use), so the template ends at +0x12f. */
struct ActorDeclaration {
    float rotation[4];           /* +0x00 the orientation quaternion (quat_to_matrix's input; verified) */
    RwV3d position;              /* +0x10 (verified: passed as actor_create's position) */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    int kind;                    /* +0x20 the actor's kind (verified: actor_create's first argument) */
    unsigned int flags;          /* +0x24 bit 0 set: never created (verified: actor_spawn_level_declarations) */
    char pad_28[0x08];           /* +0x28 0 in every declaration on the disc; brings the template to +0x30 (verified:
                                  * disc data) */
    char data[0x0c];             /* +0x30 the template's first 0x0c bytes; its address is actor_create's data (verified use) */
    int exclusion;               /* +0x3c the template's type word: actor_init reads template +0x0c as the actor's type when actor_create's type is 0, as the declaration spawner passes it (verified); also the second argument actor_declaration_excluded is given, which the callee ignores */
    char kind_data_rest[0xf0];   /* +0x40 the template's remaining 0xf0 bytes (inferred from the verified use: actor_init's 0x100-byte copy ends at +0x12f) */
};                               /* 0x130 bytes (verified: the loop stride) */

void triggers_load(int offset, int count, void *base);   /* 0x19ead0: sets up the trigger list from the block at offset (arguments from level_data_load; roles inferred) */
void paths_load(int paths, int count, void *base);       /* 0x1cb780: the level's paths (arguments from level_data_load; roles inferred) */
void creature_level_data_hook(int a0, int a1);           /* 0x125f50: empty (the port's notes) */
int strings_load_stub(void);                             /* 0x1de6a0: returns -1 (verified) */
void level_set_load_flag_second_arg(int unused, int value);   /* 0x1ea1e0: level_set_load_flag(value) (verified) */
/* A pointer and a size the loaders pass around (sp+0 of level_world_load; verified). */
typedef struct LevelChunk {
    char *data;                  /* +0x00 (verified) */
    int size;                    /* +0x04 (verified) */
} LevelChunk;
extern int movie_playing AT(0x4103c4);         /* nonzero while a movie plays: movie_play does nothing then, and level_world_load builds an empty texture dictionary (inferred) */
void loading_screen_draw(void);                          /* 0x1b6660 */
void loading_progress_draw(int step, int total);         /* 0x1b67a0: the loading bar at step of total (inferred from level_world_load) */
void bitmap_slots_free_all(void);                        /* 0x1e0a40 */
void *RwTexDictionaryCreate(void);                       /* library 0x247b38 */
void RwTexDictionarySetCurrent(void *dictionary);        /* library 0x247f70 */
char *level_data_read_in_place(const char *name, int size);   /* 0x1ea168: reads size bytes of the file at level_data_offset through the stream buffer and returns the buffer; advances the offset (verified) */
int texture_dictionary_load(const char *name, LevelChunk *chunk);    /* 0x1e0a88: nonzero when a dictionary is loaded (verified; arguments from level_world_load, roles inferred) */
int stream_buffer_alloc_default(int size);               /* 0x1d9538: nonzero when it resized the stream buffer (inferred) */
int stream_buffer_size_for_level(int size);              /* 0x1d94c8: the stream buffer size to use for a level file of size bytes; 0 when no buffer is set (inferred) */
unsigned int level_data_check_buffer_size(char **out, int size);   /* 0x1ea218: warns when size exceeds the stream buffer's largest chunk; returns the usable size (inferred) */
void level_data_read_in_place_to_ptr(int unused, char **out, int size, const char *name);   /* 0x1ea1e8: *out = level_data_read_in_place(name, size) (verified) */
void bitmap_slot_load(char *name, LevelChunk *chunk, int a2, LevelChunk *extra, int slot, int flags);   /* 0x1e0840 (arguments from level_world_load; roles inferred) */
int section_slot_init_checked(char *name, int a1);       /* 0x1e8ce8 (arguments from level_world_load; roles inferred) */
void sections_build_initial(char *name, int a1, LevelChunk *chunk, int a3);   /* 0x1e8d18 (arguments from level_world_load; roles inferred) */
void model_group_load(LevelRecord *record, int a1, LevelChunk *chunk);   /* 0x1bec18 (arguments from level_world_load; the callee may change chunk->size) */
void anim_clip_register(LevelRecord *record, LevelChunk *chunk);   /* 0x19a9c8 */
int effects_init_pools(int a0, int a1, int a2);          /* 0x17cc40: returns 0 (verified; arguments from level_world_load, roles open) */
int mpps_load(char *data);                               /* 0x17ce20: returns 0, 3 or 4 (verified) */
/* Three identical fixups of mpps_load: add the offset to the pointer word at +4 of the record (verified; the records' types are open). */
void mpps_relocate_offset_a(int *record, int offset);    /* 0x17cc10 */
void mpps_relocate_offset_b(int *record, int offset);    /* 0x17cc20 */
void mpps_relocate_offset_c(int *record, int offset);    /* 0x17cc30 */
void texture_dictionary_unload(void);   /* 0x1e0bc0: frees the level's texture dictionary (inferred from its caller) */
void level_world_release(void);         /* 0x1eb308 */
void level_data_load(const char *name); /* 0x1ea250 */
void level_world_load(const char *name);   /* 0x1eaa10 */
void level_data_read_to_buffer(const char *name, void *dst, int size);   /* 0x1ea0e0: reads size bytes of the file at level_data_offset into dst and advances the offset (verified) */
void level_data_read_done(int arg1, int arg2) AT_FN(0x1ea0d8);   /* the empty completion callback level_data_read_to_buffer passes (verified; the export has no name for it) */
void level_static_init_empty_array32(void);   /* 0x1ea0a8: static constructor of an array of 32 objects whose constructor was emptied: only its counting loop is left (inferred) */
void level_set_load_flag(int value);                             /* 0x1ea1d8: stores its argument in the word at 0x410a18 (verified; the name is the export's) */

extern int global_ctors_ran AT_ABS(0x517058);      /* 1 once crt_run_global_ctors_once has run the constructors (verified) */
typedef void (*GlobalDtor)(void);
extern GlobalDtor *global_dtor_cursor AT_ABS(0x3c70e0);   /* the next global destructor to run; the list ends with a null entry (verified); the pointer advances as they run */
extern int global_ctor_table[] AT_ABS(0x3f4ac4);   /* word 0: the number of constructors, or -1 when the count is not stored (then it is the index of the last nonzero entry); words 1..n: the constructors (verified) */

void crt_run_global_dtors(void);        /* 0x1eb5f0 */
void crt_run_global_ctors(void);        /* 0x1eb648 */
void crt_run_global_ctors_once(void);   /* 0x1eb6f8 */
int actor_declaration_excluded(int a0, int a1, int a2, int a3);   /* 0x1b7070: returns 1 when a3 is 0 (verified); the caller passes 1 */
void loading_statics_init(void);   /* 0x1b6538: the counting loops of a 31 x 30 array constructor whose body is empty (inferred) */
/* The loading screen's picture file name, set by loading_image 0x1b6580 (verified). */
extern const char *loading_image_name AT(0x4112b4);
/* The four default loading pictures' names, picked by the update counter (verified: loading_image). */
extern const char *loading_default_images[4] AT(0x35e718);
const char *loading_image(void);   /* 0x1b6580: picks the loading picture for the game state: chapter openers 13, 16, 19, 26, 33, 40, 47, 59 have their own, any other state one of the four defaults by the update counter's low two bits; returns its file name (verified) */
/* The loading bar's colours, 4 bytes each (loading_progress_draw 0x1b67a0 copies them to its stack; roles inferred from which draw call gets which). */
typedef struct BarColour { unsigned char c[4]; } BarColour;   /* 4 bytes, byte-aligned: copied with lwl/lwr */
extern BarColour loading_bar_fill_colour AT_ABS(0x4104a0);
extern BarColour loading_bar_outline_colour AT_ABS(0x4104a8);

/* The level's texture dictionary (texture_dictionary_load and _unload; the load's tail also holds the unnamed 0x1e0b60, below). */
void *RwTexDictionaryForAllTextures(void *dictionary, void *(*callback)(void *texture, void *data), void *data);   /* library 0x247f90 */
int RwTexDictionaryDestroy(void *dictionary);            /* library 0x247be8 */
void *rw_tex_dictionary_for_all_dictionaries(void *(*callback)(void *dictionary, void *data), void *data);   /* library 0x248000 (the export's name) */
void *texture_reference_clamp(void *texture) AT_FN(0x1e0b60);   /* unnamed, merged into texture_dictionary_load's range: sets the texture's count at +0x50 to 1 when it is 2 or more, returns the texture (verified: the words) */
void *texture_dictionary_destroy(void *dictionary);      /* 0x1e0b80: destroys the dictionary's textures, then the dictionary; returns it (verified) */
void *RwTexDictionaryStreamRead(void *stream);      /* library 0x240600 (reads the dictionary chunk the stream is at; inferred) */
#endif
