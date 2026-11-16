/* sound_listener_from_camera 0x1adb98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * three x/y/z+1 fourth words are copied through float views (the original's lwc1/swc1) and the eye's four stores
 * are written x, y, z, then w).
 * The listener's matrix from the camera:
 * its eye, then the camera matrix's rows 0 and 1 and row 2 negated. The
 * fourth words of the rows come straight from the local matrix, which
 * camera_rotation does not write (verified: the checker clears that stack on
 * entry, GARBAGE_READERS); so m is never initialised here. The original
 * copies those three words with lwc1/swc1, as floats: the float view below
 * keeps the bits the listener gets. */
#include "sound.h"

void sound_listener_from_camera(void *camera, SoundListener *out)
{
    RwMatrix m;
    RwV3d eye;

    if (!camera)
        return;
    camera_rotation(camera, &m);
    out->row0.x = m.right.x;
    out->row0.y = m.right.y;
    out->row0.z = m.right.z;
    *(float *)&out->row0_w = *(float *)&m.flags;
    out->row1.x = m.up.x;
    out->row1.y = m.up.y;
    out->row1.z = m.up.z;
    *(float *)&out->row1_w = *(float *)&m.pad1;
    out->row2_negated.x = -m.at.x;
    out->row2_negated.y = -m.at.y;
    out->row2_negated.z = -m.at.z;
    *(float *)&out->row2_w = *(float *)&m.pad2;
    camera_eye_position(&eye, camera);
    out->eye.x = eye.x;
    out->eye.y = eye.y;
    out->eye.z = eye.z;
    out->eye_w = 1.0f;
}
