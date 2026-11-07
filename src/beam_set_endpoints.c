/* beam_set_endpoints 0x1c5978: moves a live beam (handle 0 to 32) to new start and end points and, when `refresh` is set, restores its life and colour; returns 1, or 0 for a bad or dead beam. */
#include "fx.h"

int beam_set_endpoints(int handle, RwV3d *start, RwV3d *end, int refresh)
{
    Beam *beam;
    int i;

    if ((unsigned int)handle >= 33)
        return 0;
    beam = &beams[handle];   /* handle 32 is one past the ring, as the original allows (verified: sltiu 33) */
    if (beam->life <= 0)
        return 0;
    beam->start = *start;
    beam->end = *end;
    if (refresh) {
        beam->life = beam->life_total;
        for (i = 0; i < 4; i++)
            beam->colour[i] = beam->colour_start[i];
    }
    return 1;
}
