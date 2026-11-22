/* biogrowth_update 0x12f888: byte for byte the original's (match_check.py: MATCH, 2026-11-21, a clump local,
 * the store order, and model_apply_growth declared with its two parameters).
 * Once, when the Biogrowth is shown (flag 2) and
 * has a clump, gives the clump its growth parameters (the actor's words from
 * +0x168 on, see the port's biogrowth.md) and sets the actor's fx_mode to 3.
 * Stores g.w[1..3] before g.w[4..6] and g.w[20] before
 * g.w[16..17] to match the original's register assignment and schedule (nudge: store order).
 */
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
    void *clump;
    void **slots;

    if (!actor)
        return;
    if (!(actor->flags & 2))
        return;
    if (!actor->anim)
        return;
    clump = actor->anim->clump;
    if (!clump)
        return;
    d = (float *)(ACTOR_DATA(actor));
    slots = bitmap_slots;
    g.w[1] = d[0x30 / 4];
    g.w[2] = d[0x34 / 4];
    g.w[3] = d[0x38 / 4];
    g.w[4] = d[0x24 / 4];
    g.w[5] = d[0x28 / 4];
    g.w[6] = d[0x2c / 4];
    g.w[0] = d[0x48 / 4];
    g.w[7] = d[0x3c / 4];
    g.w[8] = d[0x40 / 4];
    g.w[9] = d[0x44 / 4];
    g.w[12] = d[0x5c / 4];
    g.w[13] = d[0x60 / 4];
    g.w[14] = d[0x54 / 4];
    g.w[15] = d[0x58 / 4];
    g.w[11] = d[0x50 / 4];
    ((void **)&g)[0x28 / 4] = slots[((int *)d)[0x4c / 4]];
    g.w[19] = d[0x78 / 4];
    g.w[20] = d[0x7c / 4];
    ((void **)&g)[0x44 / 4] = slots[((int *)d)[0x68 / 4]];
    ((void **)&g)[0x40 / 4] = slots[((int *)d)[0x64 / 4]];
    g.w[21] = d[0x70 / 4];
    g.w[22] = d[0x74 / 4];
    g.w[18] = d[0x6c / 4];
    model_apply_growth(clump, &g);
    actor->fx_mode = 3;
}
