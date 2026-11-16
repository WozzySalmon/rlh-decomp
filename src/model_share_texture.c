/* model_share_texture 0x1c25c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Gives the first material of b_clump the texture (the first word) of the first material of a_clump; returns 1 when it did, 0 when either clump has no material or a_clump's has no texture (inferred from the words). */
#include "model.h"

int model_share_texture(void *a_clump, void *b_clump)
{
    void **a = model_first_material(a_clump);
    void *b = model_first_material(b_clump);
    void *texture;

    if (!a || !b)
        return 0;
    texture = ((RpMaterial *)a)->texture;
    if (!texture)
        return 0;
    return RpMaterialSetTexture(b, texture) != 0;
}
