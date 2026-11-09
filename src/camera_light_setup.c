/* camera_light_setup 0x1e8fd0: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 94 words, original 94; the room ambient's colour store is scheduled before the flags constant and the swap argument load, the original schedules it after). Run once the level's world sections are loaded: makes sure the base world (section
 * 31) is built (building the first named section when it is not), points collision_world at it, sets the actor grid up
 * for its box, clears the door portals, and adds the extra world light (a RenderWare light of type 0x80, black, radius
 * 50, in a new frame that is a child of the camera's) to that world (created the first time only). Then resets the
 * room ambient to black with radius 20 and flags 1, applies it to every section, and pops memory layer 8 (verified from
 * the code; what the light is for is open). */
#include "level_data.h"
#include "portal.h"

OWN(0x410950, void *collision_world);
OWN(0x410954, void *extra_world_light);
OWN(0x410960, int world_ambient_swap);     /* passed to sections_set_ambient_light_all; never written in this file (role inferred) */

void camera_light_setup(void)
{
    WorldSection *sections;
    void *world;
    int i;
    float colour[4];
    RwObject *view;
    RwObject *light;

    mem_layer_push(8, (int)world_sections[WORLD_BASE].pool);
    sections = world_sections;
    world = sections[WORLD_BASE].world;
    if (!world) {
        for (i = 0; i < WORLD_SECTIONS; i++) {
            if (sections[i].name[0]) {
                section_build(i, 0);
                break;
            }
        }
        world = world_sections[WORLD_BASE].world;
    }
    collision_world = world;
    actor_grid_setup(&actor_grid, &world_sections[WORLD_BASE].box_min);
    door_portals_clear();
    if (!extra_world_light)
        extra_world_light = RpLightCreate(0x80);
    if (extra_world_light) {
        memset(colour, 0, 16);
        RpLightSetColor(extra_world_light, (RwV3d *)colour);
        ((RwObject *)extra_world_light)->flags = 1;
        RpLightSetRadius(extra_world_light, 50.0f);
        rw_object_set_frame(extra_world_light, RwFrameCreate());
        RpWorldAddLight(world, extra_world_light);
        view = game_view;
        light = extra_world_light;
        RwFrameAddChild(view->parent, light->parent);
    }
    room_ambient.colour = 0;
    room_ambient.flags = 1;
    room_ambient.radius = 20.0f;
    room_ambient.intensity2 = 0;
    room_ambient.intensity = 0;
    sections_set_ambient_light_all(world_ambient_swap);
    mem_layer_pop(8);
}
