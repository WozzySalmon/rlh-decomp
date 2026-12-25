/* special_fx.h: the special-effect table the tweaker script fills and the instance slots special_fx_spawn draws from
 * (batch 43 of the matching run; offsets from the disassembly (verified), roles inferred). */
#ifndef SPECIAL_FX_H
#define SPECIAL_FX_H
#include "rlh.h"
#include "actor.h"

/* The 28 bytes of an effect's settings that follow its kind (the roles are open). */
typedef struct SpecialFxPayload {
    int word[7];                 /* word[0] is compared with the third argument of special_fx_table_find for kinds 2 and 5 (verified) */
} SpecialFxPayload;

/* One effect's settings, 0x24 bytes: a table entry as special_fx_table_load builds it and a slot's data as special_fx_table_find copies it. */
typedef struct SpecialFxEntry {
    int key;                     /* +0x00 the tweaker command's word at +8 (verified: special_fx_table_load stores it, special_fx_table_find compares it with *its first argument) */
    int kind;                    /* +0x04 the internal kind special_fx_kind_map gives the script's kind (1 to 5; verified) */
    SpecialFxPayload payload;    /* +0x08 the script record's 28 bytes after its kind (verified) */
} SpecialFxEntry;

/* An instance slot: 0x28 bytes, 128 of them (special_fx_table_clear clears 0x1400 bytes; special_fx_free_slot only looks at the first 64). */
typedef struct SpecialFxSlot {
    int used;                    /* +0x00 1 while the slot is taken (verified) */
    SpecialFxEntry data;         /* +0x04 the copy of the table entry; the slot is handed out by the address of this (verified) */
} SpecialFxSlot;

extern SpecialFxEntry special_fx_table[64] AT(0x389540);    /* special_fx_table_clear clears 0x900 bytes (verified) */
extern SpecialFxSlot special_fx_slots[128] AT(0x389e40);

int special_fx_kind_map(int kind);                    /* 0x1c2920: the script kind 4 to 8 as internal kind 1, 5, 4, 2, 3; anything else 0 (verified) */
SpecialFxEntry *special_fx_free_slot(void);           /* 0x1c28c8: takes the first free of the first 64 slots and returns its data; if all are used it takes slot 64 (verified from the words) */
int special_fx_table_load(void *command);             /* 0x1c2978: appends the command's entries (count at +0x0c, 0x20 bytes each from +0x10) to the table, key from +0x08; returns 0 (the argument's type is open) */
int special_fx_table_clear(void);                     /* 0x1c2a68: clears the table, the slots and the count; returns 0 */
SpecialFxEntry *special_fx_table_find(int *key, int kind, int parameter);   /* 0x1c2ab0: the first table entry with this key and kind (and, for kinds 2 and 5, this parameter) copied to a free slot; the slot's data, or 0 */
void special_fx_slot_release(SpecialFxEntry *data);   /* 0x1c2ba0: frees the slot whose data is this */


/* Batch 44 of the matching run: the special-fx actor (kind 0x4d). Its data (actor +0x168) is the 0x44-byte record special_fx_spawn builds on its stack and hands to actor_create (verified: offsets from the words; roles inferred). */
typedef struct SpecialFxData {
    int model;                   /* +0x00 the model group special_fx_spawn gives actor_change_model (its second argument; verified) */
    int world_section;           /* +0x04 the actor's world section word (actor.h's ACTOR_WORLD_SECTION, actor +0x16c); -1 at spawn (verified: the spawn's store, and actor_integrate sets it once placed) */
    int unknown_08;              /* +0x08 word 2: 0 at spawn, nothing reads it (verified: special_fx_spawn,
                                  * special_fx_update, special_fx_delete) */
    int unknown_0c;              /* +0x0c word 3: 0 at spawn, nothing reads it (verified, as +0x08) */
    char unknown_10[0x04];       /* +0x10 word 4: nothing reads or writes it but the spawn's memset (verified) */
    int mode;                    /* +0x14 special_fx_spawn's first integer argument: 0 faces the camera, 1 follows `source` (special_fx_update; verified use) */
    float age;                   /* +0x18 0 at spawn; special_fx_update adds 1/30 per update (0x3d088889) and deletes the actor once it passes duration (verified) */
    float duration;              /* +0x1c special_fx_spawn's float argument (verified; role inferred) */
    SpecialFxEntry *slot[8];     /* +0x20 the effect entries the actor holds: special_fx_delete releases all eight; spawn fills [6] (kind 1) and [7] (kind 4) (verified) */
    Actor *source;               /* +0x40 special_fx_spawn's last argument (verified) */
} SpecialFxData;
#define SPECIAL_FX(a) ((SpecialFxData *)((char *)(a) + 0x168))

void special_fx_delete(Actor *actor);                                                       /* 0x1d42e8: releases the eight entry slots (verified) */
void special_fx_update(Actor *actor);                                                       /* 0x1d4348 */
int special_fx_message(Actor *actor, Actor *sender, int message, int *data, int data2);    /* 0x1d4920: ignores everything, returns 1 (verified) */

#endif
