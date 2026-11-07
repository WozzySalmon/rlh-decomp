/* shrapnel.h: the shrapnel actor (kind 59), a visual debris piece that
 * flies, spins and fades (the port's weapon-rules-2.md). Offsets from the
 * disassembly of shrapnel_init (verified); roles inferred. */
#ifndef SHRAPNEL_H
#define SHRAPNEL_H
#include "rlh.h"
#include "actor.h"

typedef struct ShrapnelData {
    char unknown_00[0x2c];
    float trail_cap;             /* +0x2c (actor +0x194) seconds: the trail is sized by the smaller of this and `life` (verified use; role inferred) */
    char unknown_30[0x04];
    unsigned int colour;         /* +0x34 base colour, one byte each of red, green, blue (byte 3 unused here; verified use) */
    float life;                  /* +0x38 the piece's lifetime in seconds (inferred: shrapnel_update counts it down) */
    int trail_rate;              /* +0x3c trail particles a second / 30 (inferred): count = rate * 30 * the smaller of life and trail_cap */
    char unknown_40[0x08];
    float fade;                  /* +0x48 (verified use: its negative over life is the trail's last float) */
    char unknown_4c[0x04];
    int trail;                   /* +0x50 the particle trail's handle from particle_trail_alloc (verified store) */
} ShrapnelData;
#define SHRAPNEL(a) ((ShrapnelData *)((char *)(a) + 0x168))

void shrapnel_init(Actor *actor);   /* 0x1d4a18: sets the trail's colour range from the base colour times the actor's tone and allocates its trail */

#endif
