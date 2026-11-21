/* matanim_uv_update 0x151278: byte for byte the original's (match_check.py: MATCH, 2026-11-20, case 1 assigns the
 * step to t inside the sum, t = a + (t = e->dv) (found by the permuter)).
 * The forced match's notes: the hand-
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
                t = a + (t = e->dv);   /* t takes the step first, then the sum (presumably a macro's form in the original) */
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
