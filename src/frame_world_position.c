/* frame_world_position 0x1cfcb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * position is copied through a pointer to m->pos, three float copies, not *out = m->pos's block copy).
 * Writes the world position (translation of the cached world matrix) of a RenderWare frame into `out`.
 * The export's range runs 39 words further, from +0x40: a routine it doesn't name (it copies a matrix's
 * 48 bytes from a0 to a1, with the three padding words cleared and the last set to 1.0; inferred), which
 * is not compared here. */
#include "renderware.h"

void frame_world_position(void *frame, RwV3d *out)
{
    RwMatrix *m = RwFrameGetLTM(frame);
    RwV3d *pos = &m->pos;

    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
}
