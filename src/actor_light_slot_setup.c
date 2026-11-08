/* actor_light_slot_setup 0x129218: puts a Light actor's light into one of the shared slots: moves the slot's frame to the actor's matrix, sets the radius / cone of the RenderWare light of its type, enables it, mixes its colour (phase intensity, dim colour, minimum brightness) times the tint, records the packed colour in the actor, and returns intensity x luminance (0 when the slot has no light of that type). */
#include "light.h"
#include "attach.h"
#include "renderware.h"

float actor_light_slot_setup(int slot, Actor *actor, unsigned int tint)
{
    LightSlot *s = &actor_light_slots[slot];
    LightData *data = (LightData *)((char *)actor + 0x168);
    RwMatrix *source;
    RwMatrix matrix;
    RwV3d mixed, bright, dim;
    float intensity, t, r, g, b;
    void *light;

    if (actor->attach)
        source = path_point_position(actor->attach);
    else
        source = (RwMatrix *)&actor->right;
    matrix = *source;
    frame_set_matrix(&matrix, (char *)s->frame + 16);
    RwFrameTransform(s->frame, (char *)s->frame + 16, 0);
    switch (data->type) {
    case 0x55:
        RpLightSetRadius(s->point, data->radius);
        s->light = s->point;
        break;
    case 0x54:
        s->light = s->directional;
        break;
    case 0x56:
        RpLightSetConeAngle(s->spot, (float)data->cone);
        RpLightSetRadius(s->spot, data->radius);
        s->light = s->spot;
        break;
    case 0x57:
        RpLightSetConeAngle(s->soft_spot, (float)data->cone);
        RpLightSetRadius(s->soft_spot, data->radius);
        s->light = s->soft_spot;
        break;
    }
    light = s->light;
    if (!light)
        return 0.0f;
    ((RwObject *)light)->flags = 1;
    intensity = data->intensity;
    if (data->anim)
        intensity = light_phase_intensity(actor, light_phase_duration(data->anim, data));
    light_current_colour(&mixed, data->colour, intensity);
    light_current_colour(&bright, data->colour, 1.0f);
    light_current_colour(&dim, data->colour2, 1.0f);
    t = intensity < 1.0f ? intensity : 1.0f;
    light_mix_colour(&bright, &dim, &mixed, data->exclude_word37 == 0x30, t, data->intensity, data->min_brightness);
    r = (float)(tint & 0xff) / 255.0f;
    g = (float)((tint & 0xff00) >> 8) / 255.0f;
    b = (float)((tint & 0xff0000) >> 16) / 255.0f;
    mixed.x = mixed.x * r;
    mixed.y = mixed.y * g;
    mixed.z = mixed.z * b;
    RpLightSetColor(light, &mixed);
    data->packed_colour = ((int)(mixed.x * 255.0f) & 0xff) + (((int)(mixed.y * 255.0f) & 0xff) << 8) + (((int)(mixed.z * 255.0f) & 0xff) << 16);
    return intensity * colour_luminance(mixed.x, mixed.y, mixed.z);
}
