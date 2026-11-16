/* world_section_at 0x1a0698: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Finds the world section holding the camera's eye (the old one as the hint) and stores it, except that -1 is
 * stored only while scene cameras are suspended. */
#include "camera_scene.h"
#include "path.h"

void world_section_at(Camera *camera)
{
    RwV3d p;
    int section;

    p.x = camera->eye.x;
    p.y = camera->eye.y;
    p.z = camera->eye.z;
    section = world_section_at_fn(&p, camera->section);
    if (section != -1 || camera_scene_suspended)
        camera->section = section;
}
