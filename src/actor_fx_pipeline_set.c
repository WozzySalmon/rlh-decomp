/* actor_fx_pipeline_set 0x1c2690: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Applies an effects pipeline setting (a float and a packed colour: red in the low byte, then green, blue, alpha) to every atomic of the clump through model_set_material_cb; does nothing for a null clump (verified from the words). */
#include "ammo.h"
#include "model.h"

typedef struct FxPipelineSetting {
    float amount;                /* +0x00 (verified: stored from the float argument) */
    unsigned char colour[4];     /* +0x04 (verified) */
} FxPipelineSetting;

void actor_fx_pipeline_set(void *model, float amount, unsigned int colour)
{
    FxPipelineSetting setting;
    unsigned int g = (colour & 0xff00) >> 8;
    unsigned int b = (colour >> 16) & 0xff;
    unsigned int a = colour >> 24;

    setting.amount = amount;
    setting.colour[1] = g;
    setting.colour[2] = b;
    setting.colour[3] = a;
    setting.colour[0] = colour;
    if (model)
        RpClumpForAllAtomics(model, model_set_material_cb, &setting);
}
