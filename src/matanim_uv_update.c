/* matanim_uv_update 0x151278: each tick scrolls the UV offsets of the
 * material animations of every loaded section (mode 1 adds the step, 2
 * subtracts), modulo 8 (a negative result gets 7 added, as written), with
 * optional random waits between moves. */
#include "matanim.h"
#include "screen.h"
#include "system.h"

double fmod(double x, double y);   /* 0x2820d0 */

static float wrap8(float x)
{
    float r = dptofp(fmod(fptodp(x), 8.0));

    if (r < 0.0f)
        r = r + 7.0f;   /* the original adds 7, not 8 (verified) */
    return r;
}

void matanim_uv_update(void)
{
    int s, i;

    for (s = 0; s < MATANIM_SECTIONS; s++) {
        if (world_sections[s].loaded == 0)
            continue;
        for (i = 0; i < MATANIM_ENTRIES; i++) {
            MatanimUv *e = &matanim_uvs[s][i];
            int mode;

            if (e->delay_min != 0) {
                if (e->countdown != 0 && update_counter % e->countdown != 0)
                    continue;
                if (e->delay_range != 0)
                    e->countdown = e->delay_min + rand() % e->delay_range;
            }
            mode = e->mode;
            if (mode == 1) {
                e->u = wrap8(e->u + e->du);
                e->v = wrap8(e->v + e->dv);
            } else if (mode == 2) {
                e->u = wrap8(e->u - e->du);
                e->v = wrap8(e->v - e->dv);
            }
        }
    }
}
