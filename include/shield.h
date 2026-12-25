/* shield.h: the four shield effects whose flash timers tick each update
 * (shield_flash_timers_update 0x1b9ad8). Layout from the disassembly (verified);
 * the records are 364 bytes from 0x3647b0 (the reset at 0x1b9ac0 clears 4 x 364). */
#ifndef SHIELD_H
#define SHIELD_H
#include "rlh.h"
#include "actor.h"

/* Where one flash was hit: 20 bytes each from effect +0x18, 8 of them (shield_flash; verified for the position).
 * The other 8 bytes are the pair shield_flash_animate interpolates each update (roles inferred). */
typedef struct ShieldHitPoint {
    RwV3d position;
    float scale;                 /* +0x0c interpolated from the slot's a toward 1.038 (shield_flash_animate; role inferred) */
    float alpha;                 /* +0x10 interpolated from the slot's b toward 0 (shield_flash_animate; role inferred) */
} ShieldHitPoint;

/* One flash's slot, 20 bytes each from effect +0xc0 (shield_flash; verified). */
typedef struct ShieldFlashSlot {
    float a;                     /* +0x00 shield_flash's first float (role open) */
    float b;                     /* +0x04 its second (role open) */
    float timer;                 /* +0x08 seconds: 0 at the start, +1/30 each update (verified: shield_flash_timers_update) */
    float c;                     /* +0x0c its third (role open) */
    int active;                  /* +0x10 1 while in use (verified) */
} ShieldFlashSlot;
#define SHIELD_FLASH_SLOT(effect, i) (&(effect)->slots[i])

typedef struct ShieldEffect {
    float setting_a;             /* +0x00 ShieldEffectParams.a, handed to the overlay's VU packet; role open (verified:
                                  * overlay_node_render) */
    float colour[4];             /* +0x04 the overlay's colour, red, green, blue, alpha as floats (verified:
                                  * shield_effect_attach, overlay_node_render) */
    int flash_count_copy;        /* +0x14 the flash count again, read by overlay_write_vu_constants (verified) */
    ShieldHitPoint hit_points[8]; /* +0x18 (shield_flash; the count of 8 is inferred from the layout) */
    float setting_b;             /* +0xb8 the second float argument of shield_effect_attach, handed to the overlay's VU
                                  * packet; role open (verified: overlay_node_render) */
    unsigned int flash_count;    /* +0xbc flashes in use (verified) */
    ShieldFlashSlot slots[8];    /* +0xc0 the flashes, flash_count of them in use (verified offsets; 8 is inferred:
                                  * they end where active begins, as hit_points' 8 do) */
    int active;                  /* +0x160 nonzero while the effect is in use (verified) */
    void *atomic;                /* +0x164 the RpAtomic the effect draws (verified: shield_effect_attach stores it,
                                  * shield_flash_animate passes it to overlay_atomic_render) */
    Actor *owner;                /* +0x168 the actor whose shield it is (shield_flash; verified) */
} ShieldEffect;
extern ShieldEffect shield_effects[4] AT(0x3647b0);

void shield_flash_timers_update(void);   /* 0x1b9ad8 */
void shield_flash_animate(void);   /* 0x1b9b80: advances the shield flashes (called by actor_draw_pass at the end of pass 2; what it animates is open) */
void shield_flash(Actor *actor, RwV3d *at, float a, float b, float c);   /* 0x1b9d18: starts a flash on the actor's shield effect (verified: its definition) */
void shield_effects_clear(void);   /* 0x1b9ac0: clears the 4 effects (1456 bytes; inferred) */

/* The first 0x18 bytes of a ShieldEffect and its word at +0xb8, as shield_effect_attach 0x1b9e28 sets them (verified offsets, roles inferred from its arguments). */
typedef struct ShieldEffectParams {
    float a;                     /* +0x00 the first float argument (role open) */
    float colour[4];             /* +0x04 the colour's four bytes as floats: red (byte 0), green, blue, alpha (byte 3) of the packed argument */
    unsigned int flash_count_copy;   /* +0x14 the flash count again */
} ShieldEffectParams;
#define SHIELD_EFFECT_PARAMS(effect) ((ShieldEffectParams *)(effect))
#define SHIELD_EFFECT_B(effect) (*(float *)((char *)(effect) + 0xb8))      /* the second float argument (role open) */
/* The atomic as shield_effect_attach stores it: through a cast pointer, which keeps that function's store order (verified:
 * the plain field store, (effect)->atomic, gives other words there; why is open). */
#define SHIELD_EFFECT_ATOMIC(effect) (*(void **)&(effect)->atomic)

#endif
