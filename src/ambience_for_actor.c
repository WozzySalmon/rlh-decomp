/* ambience_for_actor 0x128b28: byte for byte the original's (match_check.py: MATCH, 2026-12-24, built as C++, since
 * the colour's parts are taken into variables that are then multiplied in place by the tint's).
 * The lighting an actor gets from the level's ambience volumes, and the luminance of it kept
 * at the actor's +0x1c (tone_b). Walks the kind-34 list newest first: the first volume that is on, names the actor
 * (word 8, -1 any) and does not exclude it by kind, by Actor.type or by declaration index (words 13-24) fills in its
 * colour, its intensity at the actor and its radius. Radius 0 (word 11) gives the strength everywhere; otherwise the
 * actor must be nearer than the radius, using the positions of the actor and of the volume (their attachments' targets
 * when attached), and the strength holds to half the radius and falls to nothing at the edge; word 12 (the inner
 * fraction) starts the fade later (the same fade as ambience_message's message 0xc). The answer's colour is then
 * multiplied channel by channel by the actor's tint, kind 27 never gets below half white, and the colour and the
 * intensity are turned into light_current_colour, whose luminance goes to the actor (verified; the record is a room
 * ambient's shape, whose +0xc is the intensity the fade goes to). */
#define BUILT_AS_CXX
#include "light.h"
#include "actor_kind.h"
#include "maths.h"

/* a colour times a tint, channel by channel */
static __inline__ unsigned int colour_product(unsigned int colour, unsigned int tint)
{
    int blue = (int)(colour & 0xff);
    int green = (int)((colour & 0xff00) >> 8);
    int red = (int)((colour & 0xff0000) >> 16);

    red = (int)((float)(red * (int)((tint & 0xff0000) >> 16)) / 255.0f);
    green = (int)((float)(green * (int)((tint & 0xff00) >> 8)) / 255.0f);
    blue = (int)((float)(blue * (int)(tint & 0xff)) / 255.0f);

    return (blue & 0xff) + ((green & 0xff) << 8) + ((red & 0xff) << 16);
}

void ambience_for_actor(Actor *actor, RoomAmbient *out)
{
    Actor *volume;

    out->owner = 0;
    out->colour = 0;
    out->intensity2 = 0.0f;
    out->flags = 0;
    out->intensity = 0.0f;
    out->radius = 0.0f;
    for (volume = kind_lists[KIND_AMBIENCE].first; volume != 0; volume = volume->next_of_kind) {
        AmbienceData *d = (AmbienceData *)(ACTOR_DATA(volume));
        int *kinds = d->skip_kinds;
        int *types = d->skip_types;
        int *actors = d->skip_actors;
        RwV3d here, there;
        float radius, dist, intensity;
        int skip;
        int i;

        if (!d->on)
            continue;
        if (d->target != -1 && actor_by_decl_index(d->target) != actor)
            continue;
        skip = 0;
        for (i = 0; i < 4; i++) {
            if ((kinds[i] != 0 && actor->kind == kinds[i])
                || (types[i] != 0 && actor->type == types[i])
                || (actors[i] != -1 && actor_by_decl_index(actors[i]) == actor)) {
                skip = 1;
                break;
            }
        }
        if (skip)
            continue;
        radius = d->radius;
        if (radius != 0.0f) {
            {
                RwV3d *p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

                here.x = p->x;
                here.y = p->y;
                here.z = p->z;
            }
            {
                RwV3d *p = volume->attach ? actor_target_position(volume->attach) : &volume->pos;

                there.x = p->x;
                there.y = p->y;
                there.z = p->z;
            }
            dist = vec3_distance_inline(&here, &there);
            if (!(dist < radius))
                continue;
            dist = dist + dist - radius;
            if (dist < 0.0f)
                dist = 0.0f;
            intensity = d->intensity;
            if (d->inner != 0.0f) {
                if (d->inner < dist / radius)
                    intensity = out->intensity2
                        + (intensity - out->intensity2) * ((radius - dist) / (radius - radius * d->inner));
            } else {
                intensity = intensity + dist / radius * (out->intensity2 - intensity);
            }
            out->intensity = intensity;
            out->colour = d->colour;
            out->radius = d->radius;
            break;
        } else {
            out->intensity = d->intensity;
            out->colour = d->colour;
            out->radius = d->radius;
            break;
        }
    }
    if (actor->kind == KIND_AMMO_CARTRIDGE && out->intensity < 0.5f) {
        out->intensity = 0.5f;
        out->intensity2 = 0.5f;
        out->colour = 0xffffff;
    }
    {
        RwV3d lit;

        unsigned int tint = actor->tint;

        out->colour = colour_product(out->colour, tint);
        light_current_colour(&lit, out->colour, out->intensity);
        actor->tone_b = colour_luminance(lit.x, lit.y, lit.z);
    }
}
