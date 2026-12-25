/* shrapnel.h: the shrapnel actor (kind 59), a visual debris piece that
 * flies, spins and fades (the port's weapon-rules-2.md). Offsets from the
 * disassembly of shrapnel_init (verified); roles inferred. */
#ifndef SHRAPNEL_H
#define SHRAPNEL_H
#include "rlh.h"
#include "actor.h"

typedef struct ShrapnelData {
    int model;                   /* +0x00 the chunk's model group (verified: actor_spawn_gibs) */
    int section;                 /* +0x04 world section, -1 at spawn (verified) */
    char unknown_08[0x04];       /* +0x08 nothing uses it by name; its meaning is open */
    int template_type;           /* +0x0c 0 (verified: actor_spawn_gibs) */
    char unknown_10[0x04];       /* +0x10 nothing uses it by name; its meaning is open */
    float bounce;                /* +0x14 (actor +0x17c) speed kept on a bounce is 1 - bounce; at 1 or more the piece dies on a hit (verified use: shrapnel_update) */
    RwV3d velocity;              /* +0x18 (actor +0x180) per-second velocity (verified use) */
    float spin;                  /* +0x24 (actor +0x18c) degrees per update turned about X when it has a model (verified use) */
    char unknown_28[0x04];       /* +0x28 actor_spawn_gibs stores 0; nothing reads it (verified) */
    float time_left;             /* +0x2c (actor +0x194) seconds the piece has left, 1/30 off each update, deleted at
                                  * 0; also caps the trail's size (verified: shrapnel_update, shrapnel_init) */
    char unknown_30[0x04];       /* +0x30 0 from the spawn's memset; nothing reads it (verified) */
    unsigned int colour;         /* +0x34 base colour, one byte each of red, green, blue (byte 3 unused here; verified use) */
    float trail_life;            /* +0x38 life of the trail's particles in seconds (verified: shrapnel_update,
                                  * shrapnel_init) */
    int trail_rate;              /* +0x3c trail particles a second / 30 (inferred): count = rate * 30 * the smaller of trail_life and time_left */
    Actor *linked;               /* +0x40 (actor +0x1a8) a second actor deleted with it and moved along with it, 0 none (verified use) */
    float gravity;               /* +0x44 (actor +0x1ac) per-second pull on velocity.y; its negative is the trail's acceleration y (verified use) */
    float trail_size;            /* +0x48 start size of the trail's particles (verified: particle_trail_emit) */
    float trail_growth;          /* +0x4c size change per second of the trail's particles (verified:
                                  * particle_trail_emit) */
    int trail;                   /* +0x50 the particle trail's handle from particle_trail_alloc (verified store) */
} ShrapnelData;
#define SHRAPNEL(a) ((ShrapnelData *)((char *)(a) + 0x168))

void shrapnel_init(Actor *actor);   /* 0x1d4a18: sets the trail's colour range from the base colour times the actor's tone and allocates its trail */
void shrapnel_update(Actor *actor);   /* 0x1d4c50 */

#endif
