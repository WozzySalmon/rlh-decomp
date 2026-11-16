/* section_build 0x1e89b0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written; the x parts of
 * the centre sums read the slot's fields, y and z through pointers (the shape of an inlined vector helper),
 * game_state read into a local before the store).
 * Builds section `section`'s RenderWare world and works out its bounds. `chunk` is where the
 * section's data is in memory, or 0 to read it from the level archive (section_read_from_archive). Inside the
 * section's memory layer (layer 8, pushed with the section's pool): a section with a name streams its world from
 * the data (RwStreamOpen, the first chunk of type 11, "Textures/" as the image path, RpWorldStreamRead) and gets
 * its bounding box from the world; an empty section gets an empty world with a box of +-500. Then it works out the
 * centre of the box (the box's two corners added, times 0.5) and the radius (the largest of the three distances from
 * the centre to the far corner, times 1.1), marks the slot loaded, gives the base world (slot 31) this world when
 * it has none, adds the ambient light (section_ambient_light_create), clears and fills the material animation
 * tables, stores the bytes the build took in the slot's +0xa0 word, and, unless game_state is 6, sends message 93 to
 * kind 17 (the lights) with the section number's address as the data (verified: disassembly; what message 93 does:
 * open). */
#include "world.h"
#include "actor_kind.h"
#include "light.h"
#include "mem.h"
#include "matanim.h"
#include "renderware.h"
#include "screen.h"
#include "actor_update.h"
#include "system.h"

int section_build(int section, int chunk)
{
    WorldSection *s = &world_sections[section];
    RwV3d *box;
    int empty = 0;
    void *data = (void *)chunk;
    void *stream;
    void *world;
    unsigned int layer_start;
    int used;
    int state;
    RwV3d extent;

    layer_start = mem_layer_push(8, (int)s->pool);
    if (s->name[0] != 0) {
        if (data == 0)
            data = section_read_from_archive(section);
        stream = RwStreamOpen(3, 1, data);
        if (stream == 0)
            debug_printf("Could not open:%s \n", s->name);
        RwStreamFindChunk(stream, 11, 0, 0);
        box = &s->box_min;
        RwImageSetPath("Textures/");
        world = RpWorldStreamRead(stream);
        RwStreamClose(stream, data);
    } else {
        box = &s->box_min;
        s->box_max.z = -500.0f;
        s->box_max.y = -500.0f;
        s->box_max.x = -500.0f;
        s->box_min.z = 500.0f;
        s->box_min.y = 500.0f;
        s->box_min.x = 500.0f;
        empty = 24;
        world = RpWorldCreate((RwBBoxBounds *)box);
    }
    s->world = world;
    if (empty == 0)
        rw_world_calculate_bounding_box(world, (RwBBox *)box);
    {
        RwV3d *inf = &s->box_max;
        RwV3d *centre = &s->centre;

        centre->x = s->box_min.x + s->box_max.x;
        centre->y = box->y + inf->y;
        centre->z = box->z + inf->z;
        centre->x *= 0.5f;
        centre->y *= 0.5f;
        centre->z *= 0.5f;
        s->radius = 0;
        extent.x = s->box_min.x - s->centre.x;
        extent.y = box->y - centre->y;
        extent.z = box->z - centre->z;
    }
    if (s->radius < extent.x)
        s->radius = extent.x;
    if (s->radius < extent.y)
        s->radius = extent.y;
    if (s->radius < extent.z)
        s->radius = extent.z;
    s->radius = s->radius * 1.1f;
    s->loaded = 1;
    if (world_sections[WORLD_BASE].world == 0)
        world_sections[WORLD_BASE].world = world_sections[section].world;
    section_ambient_light_create(world);
    matanim_section_table_clear(section);
    if (section != WORLD_BASE)
        matanim_section(section);
    used = mem_layer_pop(8) - layer_start;
    state = game_state;
    s->build_bytes = used;
    if (state != 6)
        send_to_kind(0, 93, (int)&section, KIND_LIGHT, 0);
}
