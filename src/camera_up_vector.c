/* camera_up_vector 0x1a0610: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Writes the view's up vector (column 1 of the view's rows: +0x84, +0x94, +0xa4; verified: disassembly) to *out and
 * returns out; the original builds it in a stack local first (dead). */
#include "camera.h"

RwV3d *camera_up_vector(RwV3d *out, Camera *camera)
{
    RwV3d v;

    v.x = camera->view[0][1];
    v.y = camera->view[1][1];
    v.z = camera->view[2][1];
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    return out;
}
