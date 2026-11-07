/* frame_world_position 0x1cfcb0: writes the world position (translation of the cached world matrix) of a RenderWare frame into `out`. */
#include "maths.h"

RwMatrix *RwFrameGetLTM(void *frame);   /* 0x243668, RenderWare */

void frame_world_position(void *frame, RwV3d *out)
{
    RwMatrix *m = RwFrameGetLTM(frame);

    *out = m->pos;
}
