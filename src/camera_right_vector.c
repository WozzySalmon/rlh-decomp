/* camera_right_vector 0x1a0648: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Writes the view's right vector (column 0 of the view's rows: +0x80, +0x90, +0xa0; verified: disassembly) to *out and
 * returns out; the original builds it in a stack local first (dead). */
#include "camera.h"
#include "player.h"

RwV3d *camera_right_vector(RwV3d *out, Camera *camera)
{
    RwV3d v;

    v.x = camera->view[0][0];
    v.y = camera->view[1][0];
    v.z = camera->view[2][0];
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    return out;
}
