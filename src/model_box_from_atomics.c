/* model_box_from_atomics 0x1be7a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the box of a clump's helper atomics, measured with the clump's root frame set to identity (inferred from the
 * words): the frame's modelling matrix is saved, the frame loaded with identity, model_helper_box_from_clump fills
 * *box, and the saved matrix is put back (replacing, combine 0). Returns 1 when a helper atomic was found. */
#include "model.h"

int model_box_from_atomics(void *clump, RwBBox *box)
{
    RwFrame *frame = *(RwFrame **)((char *)clump + 4);
    RwMatrix saved;
    int found;

    saved = frame->modelling;
    RwFrameLoadIdentity(frame);
    found = model_helper_box_from_clump(clump, box);
    RwFrameTransform(frame, &saved, 0);
    return found;
}
