/* bfg_idle 0x105ff0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * BFG state 0 (idle). While the charge (data +0x88) is above 0 it lowers it by 1/30 s over the charge time
 * (the data float at +0x18 in mode 0, the beam, else the one at +0x34; their roles are open); when it reaches 0 it
 * clears the charge, stops the effects, sets the animation rate to 1.0 and starts clip 1 (play-once); otherwise it
 * keeps clip 0x98 running at a rate equal to the charge and updates the glow (a tail call of bfg_glow). Does
 * nothing at charge 0 (verified: disassembly; roles inferred). */
#include "bfg.h"

#define BFG_WORD_F(d, off) (*(float *)((char *)(d) + (off)))

void bfg_idle(Actor *actor)
{
    BfgData *d = BFG(actor);

    if (d->charge > 0.0f) {
        if (d->mode == 0)
            d->charge = d->charge - FRAME_TIME / BFG_WORD_F(d, 0x18);
        else
            d->charge = d->charge - FRAME_TIME / BFG_WORD_F(d, 0x34);
        if (d->charge <= 0.0f) {
            d->charge = 0.0f;
            bfg_stop_effects(actor);
            actor->anim->rate = 1.0f;
            actor_start_clip(actor, 1, 2);
        } else {
            if (actor->anim->clip != 152)
                actor_start_clip(actor, 152, 1);
            actor->anim->rate = d->charge;
            bfg_glow(actor);
        }
    }
}
