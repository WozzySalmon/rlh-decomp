/* sections_draw_portals 0x1e9818: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since both loops
 * are written plainly, a for over the portals and a while over the doors).
 * Draws a world section's translucent geometry and, recursively, its neighbours
 * through the door portals. Sections 31 and up are ignored. It marks the section SECTION_PORTAL_DRAWN, then goes
 * through every door portal: the section on the portal's far side is the other one of its pair (the pair the trigger
 * swaps to while the portal's swap trigger is set, else the normal pair); none when this section is in neither. A far
 * section already marked is skipped. Otherwise, when the portal's key trigger is set, it goes through the portal's
 * doors from the last to the first: a door whose model is loaded must be inside the camera's view (a sphere of twice
 * its radius, at its attachment's position when it has one); the first door that passes (or has no model) decides:
 * the far section is drawn (this function again) unless portal_door_open says the door is open. Last, it adds the
 * game's view camera to this section's world, binds the view, and draws the world's translucent geometry
 * (translucent_bsp_stream_read_entry, translucent_draw_section), and removes the camera again (verified: the words;
 * what the key trigger and portal_door_open mean for the picture is open). */
#include "world.h"
#include "portal.h"
#include "anim.h"
#include "bsp.h"
#include "camera.h"
#include "door.h"
#include "trigger.h"
#include "renderware.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */

void sections_draw_portals(int section)
{
    int i;
    void *world;
    int d;
    Actor *door;
    int next;

    if ((unsigned int)section >= 31)
        return;
    world_sections[section].flags |= SECTION_PORTAL_DRAWN;
    for (i = 0; i < door_portal_count; i++) {
        next = -1;
        if (trigger_get(door_portals[i].trigger)) {
            if (section == door_portals[i].alt_a)
                next = door_portals[i].alt_b;
            if (section == door_portals[i].alt_b)
                next = door_portals[i].alt_a;
        } else {
            if (section == door_portals[i].section_a)
                next = door_portals[i].section_b;
            if (section == door_portals[i].section_b)
                next = door_portals[i].section_a;
        }
        if (next == -1)
            continue;
        if (world_sections[next].flags & SECTION_PORTAL_DRAWN)
            continue;
        if (!trigger_get(door_portals[i].key))
            continue;
        d = door_portals[i].door_count;
        while (--d != -1) {
            door = door_portals[i].doors[d];
            if (door->anim->clump != 0
                && !camera_sphere_visible(&game_camera,
                                          door->attach != 0 ? actor_target_position(door->attach) : &door->pos,
                                          0, door->bounding_radius * 2.0f))
                continue;
            if (!portal_door_open(door))
                sections_draw_portals(next);
            break;
        }
    }
    world = world_sections[section].world;
    view_end_update();
    RpWorldAddCamera(world, game_view);
    view_begin_update();
    translucent_bsp_stream_read_entry(world);
    translucent_draw_section(world);
    RpWorldRemoveCamera(world, game_view);
}
