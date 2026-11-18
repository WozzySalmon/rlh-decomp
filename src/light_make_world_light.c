/* light_make_world_light 0x127d50: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * matrix copies through a local 8-aligned view (ld/sd pairs), the radius call is one statement reached from the
 * point type past the cone, and the range test is two separate ifs).
 * Makes the RenderWare light of a light actor in its world section (point, spot, soft spot or directional, with
 * its colour, radius and cone), frames it on the actor's matrix and adds it to the section's world. Returns 0 when
 * the light has no loaded section.
 * The matrix goes through a local 8-aligned view because the original copies it with ld/sd pairs (verified: its 8
 * chunk copies). The radius call is one statement reached from both the point type and the two spots, which the
 * original does with a jump past the cone (verified: its beq to the radius call's address).
 * Those two `goto framed` stay for the match: the same skip as a one-pass `do { } while (0)` with `break` leaves
 * 11 words different, and the `||` spelling of the two tests folds into one range check, 2 words short. */
#include "light.h"

/* The same 64 bytes, 8-aligned: the original copies them with ld/sd pairs. */
typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

int light_make_world_light(Actor *actor)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));
    AlignedMatrix matrix;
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
    *(AlignedMatrix *)&matrix = *(AlignedMatrix *)source;
    frame_set_matrix(&matrix.m, &((RwFrame *)frame)->modelling);

    /* The RenderWare light kind each of the game's light types makes. */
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
        /* A point light gets a radius only; the two spots add a cone on top.
         * Every other type gets neither, so both tests skip past the radius
         * call. */
        if (d->type != LIGHT_TYPE_POINT) {
            if (d->type < LIGHT_TYPE_POINT)
                goto framed;
            if (d->type >= 0x58)
                goto framed;
            RpLightSetConeAngle(light, (float)d->cone);
        }
        RpLightSetRadius(light, d->radius);
    framed:
        rw_object_set_frame(light, frame);
        RpWorldAddLight(world_sections[d->section].world, light);
    }
    d->world_light = light;
    return 1;
}
