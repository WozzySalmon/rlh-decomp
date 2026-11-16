/* fx_light_slots_apply_identity 0x189078: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * the change decomp-permuter found (2026-11-13; research/permuter/tries/fx_light_slots_apply_identity.c)).
 * Builds an identity matrix on the stack and applies it, with unit
 * scales, to all four light slots (verified from the words; the sphere pointer is passed through). The
 * original ORs the RenderWare identity bits into the flags word of the uninitialised matrix, so the word's
 * other bits are stack garbage; the stores are chained as the original's compiler emitted them. */
#include "fx_light.h"
#include "maths.h"

void fx_light_slots_apply_identity(void *sphere)
{
    RwMatrix m;

    do {   /* nudge: a block of its own keeps the original's store order */
        m.right.x = m.up.y = m.at.z = 1.0f;
        m.right.y = m.right.z = m.up.x = 0.0f;
        m.up.z = m.at.x = m.at.y = 0.0f;
        m.pos.x = m.pos.y = m.pos.z = 0.0f;
        m.flags |= 0x20003;
    } while (0);
    fx_light_slots_apply(&m, sphere, 1.0f, 1.0f);
}
