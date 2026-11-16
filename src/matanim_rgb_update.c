/* matanim_rgb_update 0x1514b8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the wrap is
 * a static inline writing through its pointer (a store, and a second store when the result is negative), the mode
 * test is a switch, a mode-3 colour goes through two 16-byte locals, and the brightest channel is MAX(MAX(red,
 * green), blue) written out).
 * Each tick animates the material colour
 * entries of every loaded section: modes 1 and 2 add or subtract a step
 * per channel modulo 1 (a negative result gets 1 added); mode 3 takes the
 * current colour of its light (all three channels set to the brightest
 * when the light's `mono` word is set).
 *
 * The shapes the original has (verified): the mode test is a switch; a
 * mode-3 colour goes through two 16-byte locals, the one the call fills and
 * a copy of it; the wrap is a helper writing through its pointer, which
 * stores the result and then stores it again when it is negative; and the
 * brightest channel is MAX(MAX(red, green), blue) written out, so the
 * compiler makes the red-green test twice. The mono stores are written b, g,
 * r: that order is what the compiler turns into the original's r, b, g. */
#include "matanim.h"
#include "light.h"
#include "renderware.h"
#include "system.h"


/* Keeps *p modulo 1, a negative result taken up by 1. The original stores
 * the result and, when it is negative, stores it again (verified: the first
 * store sits in the bc1f's delay slot). */
static inline void wrap1(float *p, float value)
{
    float r = dptofp(fmod(fptodp(value), 1.0));

    *p = r;
    if (r < 0.0f)
        *p = r + 1.0f;
}

void matanim_rgb_update(void)
{
    int s, i;

    for (s = 0; s < MATANIM_SECTIONS; s++) {
        if (world_sections[s].loaded == 0)
            continue;
        for (i = 0; i < MATANIM_ENTRIES; i++) {
            MatanimRgb *e = &matanim_rgbs[s][i];

            switch (e->mode) {
            case 1:
                wrap1(&e->r, e->r + e->dr);
                wrap1(&e->g, e->g + e->dg);
                wrap1(&e->b, e->b + e->db);
                break;
            case 2:
                wrap1(&e->r, e->r - e->dr);
                wrap1(&e->g, e->g - e->dg);
                wrap1(&e->b, e->b - e->db);
                break;
            case 3:
                if (e->light != 0) {
                    LightData *l = (LightData *)((char *)e->light + 0x168);
                    RwRGBAReal c, lit;
                    float m;

                    light_current_colour((RwV3d *)&lit, l->packed_colour, 1.0f);
                    c = lit;
                    if (l->mono != 0) {
                        m = (c.red > c.green ? c.red : c.green) > c.blue
                            ? (c.red > c.green ? c.red : c.green) : c.blue;
                        e->b = m;
                        e->g = m;
                        e->r = m;
                    } else {
                        e->r = c.red;
                        e->g = c.green;
                        e->b = c.blue;
                    }
                }
                break;
            }
        }
    }
}
