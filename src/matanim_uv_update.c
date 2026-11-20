/* matanim_uv_update 0x151278: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 140 words, original 140;
 * the two loaded floats of the u and v sums sit in f1 and f0 where the original has f0 and f12; 2026-11-20: was a
 * forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the hand-
 * inlined wrap (u in each mode arm, one shared tail for v), a switch on the mode, a zero set in each arm (a
 * local), and the add arm's dv pinned to $f12.
 * Each tick scrolls the UV offsets of the
 * material animations of every loaded section (mode 1 adds the step, 2
 * subtracts), modulo 8 (a negative result gets 7 added, as written), with
 * optional random waits between moves. */
#include "matanim.h"
#include "screen.h"
#include "system.h"


void matanim_uv_update(void)
{
    int s, i;

    for (s = 0; s < MATANIM_SECTIONS; s++) {
        if (world_sections[s].loaded == 0)
            continue;
        for (i = 0; i < MATANIM_ENTRIES; i++) {
            MatanimUv *e = &matanim_uvs[s][i];
            int mode;
            float r, a, t, zero;
            float b;

            if (e->delay_min != 0) {
                if (e->countdown != 0 && update_counter % e->countdown != 0)
                    continue;
                if (e->delay_range != 0)
                    e->countdown = e->delay_min + rand() % e->delay_range;
            }
            mode = e->mode;
            switch (mode) {
            case 1:
                zero = 0.0f;
                r = dptofp(fmod(fptodp(e->u + e->du), 8.0));
                e->u = r;
                if (r < zero)
                    e->u = r + 7.0f;   /* the original adds 7, not 8 (verified) */
                a = e->v;
                b = e->dv;
                t = a + b;
                break;
            case 2:
                zero = 0.0f;
                r = dptofp(fmod(fptodp(e->u - e->du), 8.0));
                e->u = r;
                if (r < zero)
                    e->u = r + 7.0f;
                a = e->v;
                t = e->dv;
                t = a - t;
                break;
            default:
                continue;
            }
            r = dptofp(fmod(fptodp(t), 8.0));
            e->v = r;
            if (r < zero)
                e->v = r + 7.0f;
        }
    }
}
