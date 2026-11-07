/* shield.h: the four shield effects whose flash timers tick each update
 * (shield_flash_timers_update 0x1b9ad8). Layout from the disassembly (verified);
 * the records are 364 bytes from 0x3647b0 (the reset at 0x1b9ac0 clears 4 x 364). */
#ifndef SHIELD_H
#define SHIELD_H
#include "rlh.h"
#include "actor.h"

typedef struct ShieldFlash {
    float timer;                 /* +0x00 seconds, +1/30 each update (verified) */
    char unknown_04[0x10];
} ShieldFlash;

typedef struct ShieldEffect {
    char unknown_00[0xbc];
    unsigned int flash_count;    /* +0xbc flashes in use (verified) */
    char unknown_c0[8];
    ShieldFlash flashes[1];      /* +0xc8 flash_count of them, 20 bytes each (verified; the array's real size is open) */
    char unknown_dc[0x160 - 0xdc];
    int active;                  /* +0x160 nonzero while the effect is in use (verified) */
    char unknown_164[0x16c - 0x164];
} ShieldEffect;
extern ShieldEffect shield_effects[4] AT(0x3647b0);

void shield_flash_timers_update(void);   /* 0x1b9ad8 */
void shield_flash(Actor *actor, RwV3d *at, float a, float b, float c) AT(0x1b9d18);

#endif
