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
    char unknown_08[0x04];
    int template_type;           /* +0x0c 0 (verified: actor_spawn_gibs) */
    char unknown_10[0x04];
    float bounce;                /* +0x14 (actor +0x17c) speed kept on a bounce is 1 - bounce; at 1 or more the piece dies on a hit (verified use: shrapnel_update) */
    RwV3d velocity;              /* +0x18 (actor +0x180) per-second velocity (verified use) */
    float spin;                  /* +0x24 (actor +0x18c) degrees per update turned about X when it has a model (verified use) */
    char unknown_28[0x04];       /* +0x28 actor_spawn_gibs stores 0; nothing reads it (verified) */
    float trail_cap;             /* +0x2c (actor +0x194) seconds left, counted down by 1/30 each update (shrapnel_update; verified); shrapnel_init reads it as the cap:  the trail is sized by the smaller of this and `life` (verified use; role inferred) */
    char unknown_30[0x04];       /* +0x30 0 from the spawn's memset; nothing reads it (verified) */
    unsigned int colour;         /* +0x34 base colour, one byte each of red, green, blue (byte 3 unused here; verified use) */
    float life;                  /* +0x38 the piece's lifetime in seconds (inferred: shrapnel_update counts it down) */
    int trail_rate;              /* +0x3c trail particles a second / 30 (inferred): count = rate * 30 * the smaller of life and trail_cap */
    Actor *linked;               /* +0x40 (actor +0x1a8) a second actor deleted with it and moved along with it, 0 none (verified use) */
    float gravity;               /* +0x44 (actor +0x1ac) per-second pull on velocity.y; its negative is the trail's acceleration y (verified use) */
    float fade;                  /* +0x48 (verified use: its negative over life is the trail's last float) */
    float trail_param;           /* +0x4c passed as the last float of particle_trail_emit (verified use; role open) */
    int trail;                   /* +0x50 the particle trail's handle from particle_trail_alloc (verified store) */
} ShrapnelData;
#define SHRAPNEL(a) ((ShrapnelData *)((char *)(a) + 0x168))

void shrapnel_init(Actor *actor);   /* 0x1d4a18: sets the trail's colour range from the base colour times the actor's tone and allocates its trail */
void shrapnel_update(Actor *actor);   /* 0x1d4c50 */

#endif
