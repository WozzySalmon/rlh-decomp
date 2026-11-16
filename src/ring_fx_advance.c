/* ring_fx_advance 0x1d1ab8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * one update of a ring-effect slot. Once progress has reached 1.0 it is held at 1.0 and nothing moves; otherwise
 * each particle is placed at its angle's cosine and sine times its speed times the progress, and the progress
 * grows by 0.02 (verified from the words). */
#include "screenfx.h"
#include "maths.h"

void ring_fx_advance(RingFx *slot)
{
    int i, n;

    if (1.0f <= slot->v.progress) {
        slot->v.progress = 1.0f;
        return;
    }
    n = slot->v.count;
    for (i = 0; i < n; i++) {
        RingFxParticle *p = (RingFxParticle *)slot + i;
        float scale = p[1].speed * slot->v.progress;

        p[1].x = cos_table[p[1].angle & 0x7ff] * scale;
        p[1].z = sin_table[p[1].angle & 0x7ff] * scale;
    }
    slot->v.progress = slot->v.progress + 0.02f;
}
