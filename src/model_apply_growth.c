/* model_apply_growth 0x1c2838: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Does nothing unless the clump and the parameters are both non-null; then hands the parameters to every unskinned atomic of the clump (model_growth_cb). The third parameter gameplay.h declares is not used (verified from the words: only a0 and a1 are read).
 * The export's range also holds actor_fx_pipeline_save_cb at 0x1c2858 (not written here). */
#include "gameplay.h"
#include "model.h"

void model_apply_growth(void *clump, void *parameters, void *texture)
{
    if (clump && parameters)
        RpClumpForAllAtomics(clump, model_growth_cb, parameters);
}
