/* camera_set_section 0x1a0680: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the camera's world section and builds it if not yet built (a tail call). */
#include "camera.h"
#include "world.h"

void camera_set_section(Camera *camera, int section)
{
    camera->section = section;
    section_build_if_unbuilt(section);
}
