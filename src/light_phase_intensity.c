/* light_phase_intensity 0x1277a0: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 42 words, original
 * 44; the phase arm's floats swap f0 and f1, and the arm jumps back where the original falls through to a divide
 * (the original has two words more); 2026-11-20: was a forced match, its register pin dropped by the owner's rule
 * of 2026-11-19). The forced match's notes: it is a switch (the compare tree splits at 3) whose case 1 falls
 * through to case 2, and case 3's phase time is pinned to $f0, which keeps its multiply-divide tail apart from
 * case 1's.
 * The light's intensity part-way through its current phase
 * (2 full; 1 rising over `seconds`; 3 falling; else 0) as the original writes it.
 *
 * The original dispatches with a switch: its compare tree is the two-way split at 3 that
 * expand_end_case makes for cases 1, 2 and 3, and case 1 falls through to case 2's
 * `return d->intensity` when no time is left in the phase.
 *
 * The case-3 pin is why it matched: with the phase time in $f0 the case-3 multiply writes
 * $f1, so its multiply/divide/return tail differs from case 1's. Written freely it comes out
 * in $f0, the same instructions as case 1's tail, and the delayed-branch pass (reorg) then
 * merges the two into one block, a `b` to case 1's multiply and three words shorter. The
 * original kept them apart, with the phase time in $f0; the pin itself writes no instruction. */
#include "light.h"

float light_phase_intensity(Actor *actor, float seconds)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));

    switch (d->anim) {
    case 1:
        if (seconds != 0.0f)
            return d->intensity * d->phase_time / seconds;
        /* no time left in the phase: case 2's return, the full intensity */
    case 2:
        return d->intensity;
    case 3:
        if (seconds != 0.0f) {
            float phase;
            float gone, level;

            phase = d->phase_time;
            gone = seconds - phase;
            level = d->intensity * gone;
            return level / seconds;
        }
    default:
        return 0.0f;
    }
}
