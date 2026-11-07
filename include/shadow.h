/* shadow.h: the table of actors that cast a spawned shadow. Offsets are
 * from the disassembly (verified) unless marked. */
#ifndef SHADOW_H
#define SHADOW_H
#include "rlh.h"
#include "actor.h"

#define SHADOW_SLOTS 100        /* the table has 100 entries; shadow_add_spawned fills 75 to 99 (verified) */
#define SHADOW_SPAWNED_FIRST 75

typedef struct ShadowSlot {     /* 0x10 bytes */
    Actor *actor;                /* +0x00 the casting actor, 0 free */
    char unknown_04[0x08];
    unsigned short serial;       /* +0x0c the actor's serial when added (Actor.serial, low half) (verified) */
    unsigned char shadow;        /* +0x0e the actor record's shadow byte (the byte at actor +0x1a0) (verified) */
    char unknown_0f;
} ShadowSlot;
extern ShadowSlot shadow_slots[SHADOW_SLOTS] AT(0x2dae40);

/* Kinds 5 to 7 (player, NPCs, creatures; inferred) carry a shadow word at
 * actor +0x1a0; shadow_add_spawned reads it as a word and a byte. */
typedef struct ShadowCaster {
    Actor actor;
    char unknown_168[0x38];
    int shadow;                  /* +0x1a0 nonzero: casts a spawned shadow (verified) */
} ShadowCaster;

void shadow_add_spawned(Actor *actor);   /* 0x153190 */

#endif
