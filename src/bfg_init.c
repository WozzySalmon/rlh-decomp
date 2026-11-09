/* bfg_init 0x105130: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Init of the BFG: clears its mode and charge, sets the three particle-effect handles to -1, clears the four gun and
 * beam actor pointers and arms it (state +0x270 = 1) (verified: disassembly; the overcharge, +0x8c of the data, is
 * left alone). */
#include "bfg.h"
#include "gameplay.h"

void bfg_init(Actor *actor)
{
    BfgData *d = BFG(actor);

    d->mode = 0;
    d->glow_effect = -1;
    d->spark_effect = -1;
    d->overcharge_effect = -1;
    ACTOR_STATE(actor) = 1;
    d->beam = 0;
    d->dart_gun = 0;
    d->shot_gun = 0;
    d->missile_gun = 0;
    d->charge = 0;
}
