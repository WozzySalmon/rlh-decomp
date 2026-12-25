/* actor_light_slot_setup 0x129218: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * matrix copy goes through an 8-byte-aligned struct (long align8[0]), the slot fields are written out per use as
 * actor_light_slots[slot], the light-kind pointer is built as the slot-0 field address plus slot*24, the kind's
 * data pointer is set after the matrix copy, and the no-light return 0 is after the if (light) block).
 * Puts a Light actor's light into one of the shared slots: moves the slot's frame to the actor's matrix, sets the
 * radius / cone of the RenderWare light of its type, enables it, mixes its colour (phase intensity, dim colour,
 * minimum brightness) times the tint, records the packed colour in the actor, and returns intensity x luminance (0
 * when the slot has no light of that type). */
#include "light.h"
#include "attach.h"
#include "renderware.h"

typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

float actor_light_slot_setup(int slot, Actor *actor, unsigned int tint)
{
    LightData *data;
    AlignedMatrix *source;
    AlignedMatrix matrix;
    RwV3d mixed, bright, dim;
    float intensity, t, r, g, b;
    void *light;
    void **p;
    void *frame_matrix;

    if (actor->attach)
        source = (AlignedMatrix *)path_point_position(actor->attach);
    else
        source = (AlignedMatrix *)&actor->right;
    matrix = *source;
    data = (LightData *)ACTOR_DATA(actor);
    frame_matrix = (char *)actor_light_slots[slot].frame + 16;
    frame_set_matrix(&matrix.m, frame_matrix);
    RwFrameTransform(actor_light_slots[slot].frame, frame_matrix, 0);
    switch (data->type) {
    case 0x54:
        actor_light_slots[slot].light = actor_light_slots[slot].directional;
        break;
    case 0x56:
        p = &actor_light_slots[0].spot;
        p = (void **)((char *)p + slot * 24);
        RpLightSetConeAngle(*p, (float)data->cone);
        RpLightSetRadius(*p, data->radius);
        actor_light_slots[slot].light = *p;
        break;
    case 0x57:
        p = &actor_light_slots[0].soft_spot;
        p = (void **)((char *)p + slot * 24);
        RpLightSetConeAngle(*p, (float)data->cone);
        RpLightSetRadius(*p, data->radius);
        actor_light_slots[slot].light = *p;
        break;
    case 0x55:
        p = &actor_light_slots[0].point;
        p = (void **)((char *)p + slot * 24);
        RpLightSetRadius(*p, data->radius);
        actor_light_slots[slot].light = *p;
        break;
    }
    light = actor_light_slots[slot].light;
    if (light) {
        ((RwObject *)light)->flags = 1;
        intensity = data->intensity;
        if (data->anim)
            intensity = light_phase_intensity(actor, light_phase_duration(data->anim, data));
        light_current_colour(&mixed, data->colour, intensity);
        light_current_colour(&bright, data->colour, 1.0f);
        light_current_colour(&dim, data->colour2, 1.0f);
        t = intensity < 1.0f ? intensity : 1.0f;
        light_mix_colour(&bright, &dim, &mixed, data->exclude_kind_4 == 0x30, t, data->intensity, data->min_brightness);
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
    return 0.0f;
}
