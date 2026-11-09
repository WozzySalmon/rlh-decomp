/* bfg_stop_effects 0x105f80: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stops the BFG's three looping particle effects (glow, sparks, overcharge glow) and sets each handle back to -1
 * (verified: disassembly). */
#include "bfg.h"

void bfg_stop_effects(Actor *actor)
{
    BfgData *d = BFG(actor);

    if (d->glow_effect >= 0)
        effect_stop(d->glow_effect, 1);
    d->glow_effect = -1;
    if (d->spark_effect >= 0)
        effect_stop(d->spark_effect, 1);
    d->spark_effect = -1;
    if (d->overcharge_effect >= 0)
        effect_stop(d->overcharge_effect, 1);
    d->overcharge_effect = -1;
}
