/* light_make_world_light 0x127d50: makes the RenderWare light of a light
 * actor in its world section (point, spot, soft spot or directional, with
 * its colour, radius and cone), frames it on the actor's matrix and adds it
 * to the section's world. Returns 0 when the light has no loaded section. */
#include "light.h"

int light_make_world_light(Actor *actor)
{
    LightData *d = (LightData *)((char *)actor + 0x168);
    WorldSection *section;
    RwMatrix matrix;
    RwV3d colour;
    void *frame, *light;
    RwMatrix *source;
    RwV3d *pos;
    int kind;

    if (d->section == -1) {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        d->section = world_section_at_fn(pos, d->section);
        if (d->section == -1) {
            d->world_light = 0;
            return 0;
        }
    }
    if (world_sections[d->section].world == 0) {
        d->world_light = 0;
        return 0;
    }
    frame = RwFrameCreate();
    source = actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)&actor->right;
    matrix = *source;
    frame_set_matrix(&matrix, (char *)frame + 0x10);

    if (d->type == LIGHT_TYPE_SPOT)
        kind = 0x81;
    else if (d->type == LIGHT_TYPE_SOFT_SPOT)
        kind = 0x82;
    else if (d->type == LIGHT_TYPE_POINT)
        kind = 0x80;
    else
        kind = 1;
    light = RpLightCreate(kind);
    if (light) {
        light_current_colour(&colour, d->colour, d->intensity);
        RpLightSetColor(light, &colour);
        ((RwObject *)light)->flags = 0;
        if (d->type == LIGHT_TYPE_POINT) {
            RpLightSetRadius(light, d->radius);
        } else if (d->type > LIGHT_TYPE_POINT && d->type < 0x58) {
            RpLightSetConeAngle(light, (float)d->cone);
            RpLightSetRadius(light, d->radius);
        }
        rw_object_set_frame(light, frame);
        section = &world_sections[d->section];
        RpWorldAddLight(section->world, light);
    }
    d->world_light = light;
    return 1;
}
