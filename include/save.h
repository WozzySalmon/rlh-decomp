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

#endif
