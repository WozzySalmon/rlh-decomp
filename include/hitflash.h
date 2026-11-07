/* hitflash.h: the on-screen hit flash (record at 0x2b3630; inferred from screen_hit_flash_start). */
#ifndef HITFLASH_H
#define HITFLASH_H
#include "rlh.h"

typedef struct HitFlash {
    float strength;              /* +0x00 0 when none is running (verified: tested before starting) */
    float start_tick;            /* +0x04 update_counter when it started (verified) */
    int colour;                  /* +0x08 packed colour (inferred) */
} HitFlash;
extern HitFlash hit_flash AT(0x2b3630);

void screen_hit_flash_start(int colour, float strength);   /* 0x110050 */

#endif
