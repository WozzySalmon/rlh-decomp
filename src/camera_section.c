/* camera_section 0x1a0690: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The camera's world section. */
#include "camera.h"

int camera_section(Camera *camera)
{
    return camera->section;
}
