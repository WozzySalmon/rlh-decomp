/* decal_update 0x1df058: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since an empty statement
 * before the last colour store (decomp-permuter, 2026-11-13)).
 * For each decal whose second_scale is above 0 (a second colour was given): takes 1/30 off it; at 0 or below, sets
 * it to 0 and uses the second colour; otherwise eases each colour byte from colour_a toward colour_b by 1 -
 * second_scale / 2, rounded to nearest. Then writes the colour into the six vertices of the decal's quad (verified
 * from the words). Closest attempt, unchecked: 5 words differ from the original (match_check.py 2026-11-13,
 * written): the vertex loop's counter step is scheduled after the first store here, after the pointer step in the
 * original. */
#include "decal.h"
#include "system.h"

void decal_update(void)
{
    Decal *decal;
    unsigned char colour[4];
    DecalVertex *vertex;
    unsigned char *out;
    float blend;
    int i, k;

    for (i = 0; i < 256; i++) {
        decal = &decal_slots[i];
        if (decal->second_scale > 0.0f) {
            decal->second_scale -= 0.033333335f;
            if (decal->second_scale <= 0.0f) {
                decal->second_scale = 0.0f;
                memcpy(colour, decal->colour_b, 4);
            } else {
                blend = 1.0f - decal_slots[i].second_scale * 0.5f;
                colour[2] = (int)((float)decal->colour_a[2] + (float)(decal->colour_b[2] - decal->colour_a[2]) * blend + 0.5f);
                colour[1] = (int)((float)decal->colour_a[1] + (float)(decal->colour_b[1] - decal->colour_a[1]) * blend + 0.5f);
                colour[0] = (int)((float)decal->colour_a[0] + (float)(decal->colour_b[0] - decal->colour_a[0]) * blend + 0.5f);
                colour[3] = (int)((float)decal->colour_a[3] + (float)(decal->colour_b[3] - decal->colour_a[3]) * blend + 0.5f);
            }
            vertex = decal_vertices[i];
            for (k = 0; k < 6; k++) {
                out = vertex[k].colour;
                out[0] = colour[2];
                out[1] = colour[1];
                out[2] = colour[0];
                do { } while (0);   /* nudge: an empty statement here keeps the original's instruction order */
                out[3] = colour[3];
            }
        }
    }
}
