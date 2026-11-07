/* save.h: the save buffer's field routines (src/serialize_*, save_*).
 * Mode bit 0 writes to the buffer, bit 1 loads from it (verified from the
 * disassembly: bit 0 picks the copy direction; serialize_block tests bit 1). */
#ifndef SAVE_H
#define SAVE_H
#include "rlh.h"
#include "actor.h"
#include "path.h"

int serialize_u32(void *field, char *buffer, int mode);     /* 0x1cc170: one aligned word; returns bytes used (verified) */
int save_word(void *field, char *buffer, int mode);         /* 0x1cc1b0: the same through the float registers (verified) */
int save_vec3(void *vector, char *buffer, int mode);        /* 0x1cc1f0: three words (verified) */
int serialize_block(Actor **field, char *buffer, int mode); /* 0x1cc268: an actor reference, saved as its id (+0x28) (verified) */
int save_bytes(void *data, int size, char *buffer, int mode);   /* 0x1cc360: size bytes at the aligned buffer position; returns size (verified) */

/* The actor list (0x410110) and a pointer to its count (0x410148; the
 * count is read through it: verified from the disassembly). */
extern char actor_list AT(0x410110);
extern int *actor_list_count AT(0x410148);
Actor *actor_list_at(void *list, int index);                /* 0x195660 */
void *memcpy(void *dst, const void *src, unsigned int size);   /* 0x28c2b4 */

/* The level's persistent stream and the checkpoint / card save (batch 45).
 * Mode: bit 0 writes, bit 1 loads; 0x49 is the automatic checkpoint, 0x29
 * the card save (verified from the callers' constants). */
int actors_serialize(int mode, char *buffer);               /* 0x193220 */
int triggers_serialize(int mode, char *buffer);             /* 0x19ed58 */
int trigger_flags_serialize(int mode, unsigned char *buffer);   /* 0x193048 */
int actor_serialize(Actor *actor, char *buffer, int mode);  /* 0x1b45e8 */
int inventory_serialize(char *buffer, int mode);            /* 0x1b4790 */
int persist_data_size(char *buffer, int size, int mode);    /* 0x1cc6a8: the size argument is unused (verified) */
void save_set_load_mode(int mode);                          /* 0x1cc758 */
void save_set_section_flag(int unused, int flag);           /* 0x1cccf0 */
void save_card_name(int unused, char *name);                /* 0x1cc7e0 */
char *save_buffer(int *size, int flags);                    /* 0x1cccf8: returns the buffer, its size in *size */
char *save_named_buffer(int unused, char *name, int *size, int flags);   /* 0x1ccd80 */
int save_game_to_memory(int unused, int mode);              /* 0x1ccdc0 */

extern int voice_owner_counter AT(0x410108);   /* running voice-over id; the first word of the persistent stream (inferred: sound-camera-rules.md) */
extern int save_load_mode AT(0x4105b4);        /* set by save_set_load_mode: 1 = a fresh start on arrival (verified: script-rules.md) */
extern int save_section_flag AT(0x4105b8);     /* the flag the next level sets on entry (verified: script-rules.md) */
extern int checkpoint_size AT(0x4105b0);       /* bytes in the RAM checkpoint image, 0 until one is taken (verified) */
extern char save_name_buffer[] AT(0x496a30);   /* the card save's unique name (19 bytes cleared, then built; verified) */
extern char checkpoint_image[] AT(0x496a48);   /* the RAM checkpoint, 0x7800 bytes (verified: frontend-rules.md) */
extern char *save_state_names[] AT(0x393a40);  /* a card save's base name for each game state (verified use) */
extern char save_name_separator[] AT(0x4105f8);   /* "." (verified) */
extern int heap_state[] AT(0x364ef0);          /* [1] = the largest free block (inferred from save_buffer) */

/* The six persistence slots (verified: save_game_to_memory): 0x6008 bytes each. */
typedef struct PersistSlot {
    int state;                   /* +0x0000 the state number it belongs to (verified) */
    char data[0x6000];           /* +0x0004 */
    int size;                    /* +0x6004 bytes used; 0 = empty (verified) */
} PersistSlot;
extern PersistSlot persist_slots[6] AT(0x393bd8);

int stream_read_is_active(void);                  /* 0x1d93d0 */
void *mem_alloc_tracked(int size);                /* 0x1bb7c8 */
void mem_free_tracked(void *block);               /* 0x1bb888 */
void mem_layer_push(int layer, int a1);           /* 0x1bc7f0 */
void mem_layer_pop(int layer);                    /* 0x1bc848 */
void *memset(void *dst, int value, unsigned int size);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
int strcmp(const char *a, const char *b);

#endif
