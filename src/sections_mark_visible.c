/* sections_mark_visible 0x1e9c98: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the door
 * counter is set to 0 first and compared with the portal count, and the far-section test, step and loop jump sit
 * in a one-pass do-while).
 * Marks a world section needed and, recursively, the sections seen through the door
 * portals that join it to others. It counts its recursion depth. For each portal it finds the section on the far side
 * (the alternate pair while the portal's swap trigger is set, else the normal pair; none when this section is in
 * neither). A far section that is not marked needed yet is followed when the portal's key trigger is set and the
 * deciding door (from the last to the first: one whose model is loaded must be in the camera's view, a sphere of twice
 * its radius) is not open. While the game state is not 6 and this is the outermost call, a far section flagged
 * unneeded is first flagged keep. At the end the section of the controlled actor is marked needed (unless there is
 * none, a cinematic runs, or it is the base world) and, when the outermost call ends, every loaded section still
 * flagged unneeded is unloaded (verified: the words; what the flags mean for the draw is open). */
#include "world.h"
#include "portal.h"
#include "camera.h"
#include "camera_actor.h"
#include "door.h"
#include "gameplay.h"
#include "screen.h"
#include "script_actions.h"
#include "trigger.h"

OWN(0x410964, int door_portal_count);    /* gp-0x65f4: entries in door_portals (verified) */
OWN(0x410968, int sections_mark_depth);  /* gp-0x65f8: how many sections_mark_visible calls are running (verified: +1 on entry, -1 on exit) */

void sections_mark_visible(int section)
{
    int i;
    int next;
    int d;
    Actor *door;

    /* nudge: the door counter starts at 0 here and the portal count is compared with it, not with a constant 0
       (the original keeps that 0 in a register for the loop; found by the permuter) */
    d = 0;
    sections_mark_depth++;
    world_sections[section].flags = SECTION_NEEDED;
    i = 0;
    if (door_portal_count > d) {
    portal_loop:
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
        /* nudge: the far-section test, the step and the loop's jump are in a one-pass do-while (a macro's leftover in
           the original, presumably; found by the permuter) */
        do {
            if (next != -1) {
                if (game_state != 6 && sections_mark_depth == 1 && (world_sections[next].flags & SECTION_UNNEEDED))
                    world_sections[next].flags = SECTION_KEEP;
                if (!(world_sections[next].flags & SECTION_NEEDED) && trigger_get(door_portals[i].key)) {
                    d = door_portals[i].door_count;
                    while (--d != -1) {
                        door = door_portals[i].doors[d];
                        if (door->anim->clump != 0) {
                            if (!camera_sphere_visible(&game_camera,
                                                       door->attach != 0 ? actor_target_position(door->attach) : &door->pos,
                                                       0, door->bounding_radius * 2.0f))
                                continue;
                        }
                        if (!portal_door_open(door))
                            sections_mark_visible(next);
                        break;
                    }
                }
            }
            i++;
            if (i < door_portal_count)
                goto portal_loop;
        } while (0);
    }
    if (controlled_actor != 0 && !cinematic_mode_get() && ACTOR_WORLD_SECTION(controlled_actor) != WORLD_BASE)
        world_sections[ACTOR_WORLD_SECTION(controlled_actor)].flags |= SECTION_NEEDED;
    if (--sections_mark_depth == 0 && game_state != 6) {
        int unload;

        for (unload = WORLD_SECTIONS - 1; unload != -1; unload--) {
            if (world_sections[unload].loaded != 0 && (world_sections[unload].flags & SECTION_UNNEEDED))
                section_unload(unload);
        }
    }
}
