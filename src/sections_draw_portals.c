/* sections_draw_portals 0x1e9818: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 159 words, original
 * 159; without the pin and the extra uses the loop index, its +1 and the -1 sentinel take other saved registers
 * (s4, s3 and s2 where the original has s2, s3 and s3), and one branch-likely becomes a plain branch; 2026-11-20:
 * was a forced match, its register pin and two empty asms dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: extra asm input operands raised the allocator priority of i and i+1, and reading
 * door_portal_count into count before the tail label let reorg copy that load into the branch delay slots.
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
 * what the key trigger and portal_door_open mean for the picture is open).
 * The loop is written with a goto because the original's was not loop-optimised; i+1 is shared as the original's. */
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
    int count;
    int next;
    void *world;
    int d;
    Actor *door;

    if ((unsigned int)section >= 31)
        return;
    world_sections[section].flags |= SECTION_PORTAL_DRAWN;
    i = 0;
    if (door_portal_count > 0) {
    portal_loop:
        {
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
            if (next != -1 && !(world_sections[next].flags & SECTION_PORTAL_DRAWN)) {
                do {
                    if (trigger_get(door_portals[i].key)) {
                        d = door_portals[i].door_count - 1;
                        if (d != -1) {
                            do {
                                door = door_portals[i].doors[d];
                                if (door->anim->clump != 0 && !camera_sphere_visible(&game_camera,
                                                           door->attach != 0 ? actor_target_position(door->attach) : &door->pos,
                                                           0, door->bounding_radius * 2.0f))
                                    goto dec;
                                if (!portal_door_open(door))
                                    sections_draw_portals(next);
                                break;
                            dec: d--;
                            } while (d != -1);
                        }
                    }
                } while (0);
            }
            count = door_portal_count;
        tail_label:
            i++;
            if (i < count)
                goto portal_loop;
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
