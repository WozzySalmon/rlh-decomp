/* biogrowth_update 0x12f888: once, when the Biogrowth is shown (flag 2) and
 * has a clump, gives the clump its growth parameters (the actor's words from
 * +0x168 on, see the port's biogrowth.md) and sets +0x54 to 3. */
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
    void *texture;

    if (!actor)
        return;
    if (!(actor->flags & 2))
        return;
    if (!actor->anim)
        return;
    if (!actor->anim->clump)
        return;
    d = (float *)((char *)actor + 0x168);
    texture = bitmap_slots[((int *)d)[0x4c / 4]];
    g.w[0] = d[0x48 / 4];
    g.w[1] = d[0x30 / 4];
    g.w[2] = d[0x34 / 4];
    g.w[3] = d[0x38 / 4];
    g.w[4] = d[0x24 / 4];
    g.w[5] = d[0x28 / 4];
    g.w[6] = d[0x2c / 4];
    g.w[7] = d[0x3c / 4];
    g.w[8] = d[0x40 / 4];
    g.w[9] = d[0x44 / 4];
    ((int *)&g)[0x28 / 4] = (int)texture;
    g.w[0x2c / 4] = d[0x50 / 4];
    g.w[0x30 / 4] = d[0x5c / 4];
    g.w[0x34 / 4] = d[0x60 / 4];
    g.w[0x38 / 4] = d[0x54 / 4];
    g.w[0x3c / 4] = d[0x58 / 4];
    ((int *)&g)[0x44 / 4] = (int)bitmap_slots[((int *)d)[0x68 / 4]];
    ((int *)&g)[0x40 / 4] = (int)bitmap_slots[((int *)d)[0x64 / 4]];
    g.w[0x48 / 4] = d[0x6c / 4];
    g.w[0x4c / 4] = d[0x78 / 4];
    g.w[0x50 / 4] = d[0x7c / 4];
    g.w[0x54 / 4] = d[0x70 / 4];
    g.w[0x58 / 4] = d[0x74 / 4];
    model_apply_growth(actor->anim->clump, &g, texture);
    *(int *)((char *)actor + 0x54) = 3;
}
