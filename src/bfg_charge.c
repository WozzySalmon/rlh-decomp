/* bfg_charge 0x1060f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The export's range for it runs on into the next routine (state 2, 0x106218, bfg_beam_update in bfg.h); only this
 * routine's 71 words are written and compared.
 * BFG state 1 (charging). Raises the charge (data +0x88) by 1/30 s over the charge fill time (beam_charge_time in
 * mode 0, else other_charge_time), at most to 1.0; while the overcharge (+0x8c) is above 0 and below 1.0 raises it by
 * 1/30 s over the beam_charge_time; keeps clip 0x98 running at a rate equal to the charge and updates the glow (a tail
 * call of bfg_glow) (verified: disassembly; roles inferred). */
#include "bfg.h"

void bfg_charge(Actor *actor)
{
    BfgData *d = BFG(actor);

    if (d->charge < 1.0f) {
        if (d->mode == 0)
            d->charge = d->charge + FRAME_TIME / d->beam_charge_time;
        else
            d->charge = d->charge + FRAME_TIME / d->other_charge_time;
        if (d->charge > 1.0f)
            d->charge = 1.0f;
    }
    if (d->overcharge > 0.0f && d->overcharge < 1.0f)
        d->overcharge = d->overcharge + FRAME_TIME / d->beam_charge_time;
    if (actor->anim->clip != 152)
        actor_start_clip(actor, 152, 1);
    actor->anim->rate = d->charge;
    bfg_glow(actor);
}
