/* biogrowth_update 0x12f888: byte for byte the original's (match_check.py: MATCH, 2026-11-17, r1273's 2-word file with an empty tied asm after the b64 load and the float loads in the order v18, v20, v21, v22 (lead, 2026-11-17)).
 * Once, when the Biogrowth is shown (flag 2) and
 * has a clump, gives the clump its growth parameters (the actor's words from
 * +0x168 on, see the port's biogrowth.md) and sets the actor's fx_mode to 3. */
#include "bitmap.h"
#include "gameplay.h"

/* The parameter block on the caller's stack (0x5c bytes), copied word for
 * word from the actor's data (verified: the layout of the stores). */
/* Stays here: the stack frame model_apply_growth reads (23 words, only partly named; open). */
typedef struct GrowthParameters {
    float w[23];
} GrowthParameters;

void biogrowth_update(Actor *actor)
{
    float *d;
    GrowthParameters g;
    /* nudge: this word stays in the register the clump reads it from. */
    register float v4 asm("$f0");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v5 asm("$f1");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v6 asm("$f2");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v0 asm("$f3");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v1 asm("$f15");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v2 asm("$f14");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v3 asm("$f13");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v7 asm("$f4");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v8 asm("$f5");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v9 asm("$f6");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v12 asm("$f7");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v13 asm("$f8");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v14 asm("$f9");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v15 asm("$f10");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v11 asm("$f11");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v19 asm("$f12");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v20 asm("$f0");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v21 asm("$f1");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v22 asm("$f2");
    /* nudge: this word stays in the register the clump reads it from. */
    register float v18 asm("$f3");
    /* nudge: texture lands in a2 where the callee reads it. */
    register void *texture asm("$6");
    /* nudge: the slot table base stays in t0. */
    register void **slots asm("$8");
    /* nudge: keep the b64 slot address in a2 after texture is stored. */
    register void **p64 asm("$6");
    /* nudge: keep this slot lookup in the register the clump stores use. */
    register int i64 asm("$6");
    /* nudge: keep this slot lookup in the register the clump stores use. */
    register void * b68 asm("$7");
    /* nudge: keep this slot lookup in the register the clump stores use. */
    register void * b64 asm("$8");

    if (!actor)
        return;
    if (!(actor->flags & 2))
        return;
    if (!actor->anim)
        return;
    if (!actor->anim->clump)
        return;
    d = (float *)(ACTOR_DATA(actor));
    slots = bitmap_slots;
    texture = slots[((int *)d)[0x4c / 4]];
    v4 = d[0x24 / 4];
    g.w[4] = v4;
    v5 = d[0x28 / 4];
    g.w[5] = v5;
    v6 = d[0x2c / 4];
    g.w[6] = v6;
    v0 = d[0x48 / 4];
    g.w[0] = v0;
    v1 = d[0x30 / 4];
    g.w[1] = v1;
    v2 = d[0x34 / 4];
    g.w[2] = v2;
    v3 = d[0x38 / 4];
    g.w[3] = v3;
    v7 = d[0x3c / 4];
    g.w[7] = v7;
    v8 = d[0x40 / 4];
    g.w[8] = v8;
    v9 = d[0x44 / 4];
    g.w[9] = v9;
    v12 = d[0x5c / 4];
    g.w[12] = v12;
    v13 = d[0x60 / 4];
    g.w[13] = v13;
    v14 = d[0x54 / 4];
    g.w[14] = v14;
    v15 = d[0x58 / 4];
    g.w[15] = v15;
    v11 = d[0x50 / 4];
    g.w[11] = v11;
    v19 = d[0x78 / 4];
    ((int *)&g)[0x28 / 4] = (int)texture;
    v18 = d[0x6c / 4];
    v20 = d[0x7c / 4];
    v21 = d[0x70 / 4];
    v22 = d[0x74 / 4];
    *(volatile float *)&g.w[19] = v19;
    g.w[20] = v20;
    b68 = slots[((int *)d)[0x68 / 4]];
    ((int *)&g)[0x44 / 4] = (int)b68;
    i64 = *(volatile int *)&((int *)d)[0x64 / 4];
    p64 = &slots[i64];
    b64 = *p64;
    asm("" : "=&r"(b64) : "0"(b64));   /* nudge: one more step after the b64 load, so it is scheduled before the float loads; emits nothing */
    ((int *)&g)[0x40 / 4] = (int)b64;
    g.w[21] = v21;
    g.w[22] = v22;
    g.w[18] = v18;
    model_apply_growth(actor->anim->clump, &g, texture);
    actor->fx_mode = 3;
}
