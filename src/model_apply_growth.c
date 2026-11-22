/* model_apply_growth 0x1c2838: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Does nothing unless the clump and the parameters are both non-null; then hands the parameters to every unskinned atomic of the clump (model_growth_cb). It takes two parameters (verified from the words: only a0 and a1 are read; gameplay.h declared a third until 2026-11-21).
 * The export's range also holds actor_fx_pipeline_save_cb at 0x1c2858, written at the end of this file. */
#include "gameplay.h"
#include "model.h"

void model_apply_growth(void *clump, void *parameters)
{
    if (clump && parameters)
        RpClumpForAllAtomics(clump, model_growth_cb, parameters);
}

/* actor_fx_pipeline_save_cb 0x1c2858 (no export entry: in model_apply_growth's range): notes the atomic's
 * pipeline word in found[1]; when it has one, keeps the atomic in found[0] and stops the walk (verified from
 * the words). */
void *actor_fx_pipeline_save_cb(void *atomic, void **found)
{
    void *pipeline = ((RpAtomic *)atomic)->pipeline;

    found[1] = pipeline;
    if (pipeline) {
        found[0] = atomic;
        return 0;
    }
    return atomic;
}
