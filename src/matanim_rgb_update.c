/* matanim_rgb_update 0x1514b8: each tick animates the material colour
 * entries of every loaded section: modes 1 and 2 add or subtract a step
 * per channel modulo 1 (a negative result gets 1 added); mode 3 takes the
 * current colour of its light (all three channels set to the brightest
 * when the light's `mono` word is set). */
#include "matanim.h"
#include "light.h"
#include "system.h"

double fmod(double x, double y);   /* 0x2820d0 */

static float wrap1(float x)
{
    float r = dptofp(fmod(fptodp(x), 1.0));

    if (r < 0.0f)
        r = r + 1.0f;
    return r;
}

void matanim_rgb_update(void)
{
    int s, i;

    for (s = 0; s < MATANIM_SECTIONS; s++) {
        if (world_sections[s].loaded == 0)
            continue;
        for (i = 0; i < MATANIM_ENTRIES; i++) {
            MatanimRgb *e = &matanim_rgbs[s][i];

            if (e->mode == 1) {
                e->r = wrap1(e->r + e->dr);
                e->g = wrap1(e->g + e->dg);
                e->b = wrap1(e->b + e->db);
            } else if (e->mode == 2) {
                e->r = wrap1(e->r - e->dr);
                e->g = wrap1(e->g - e->dg);
                e->b = wrap1(e->b - e->db);
            } else if (e->mode == 3 && e->light != 0) {
                LightData *l = (LightData *)((char *)e->light + 0x168);
                struct { RwV3d v; float w; } c;

                light_current_colour(&c.v, l->packed_colour, 1.0f);
                if (l->mono != 0) {
                    float m;

                    if (c.v.y < c.v.x) {
                        m = c.v.z < c.v.x ? c.v.x : c.v.z;
                    } else {
                        m = c.v.z < c.v.y ? c.v.y : c.v.z;
                    }
                    e->r = m;
                    e->b = m;
                    e->g = m;
                } else {
                    e->r = c.v.x;
                    e->b = c.v.z;
                    e->g = c.v.y;
                }
            }
        }
    }
}
