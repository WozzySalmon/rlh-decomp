/* ambience_for_actor 0x128b28: the lighting an actor gets from the level's
 * ambience volumes, and the luminance of it kept at the actor's +0x1c
 * (tone_b). Walks the kind-34 list newest first: the first volume that is
 * on, names the actor (word 8, -1 any) and does not exclude it by kind, by
 * Actor.type or by declaration index (words 13-24) fills in its colour, its
 * intensity at the actor and its radius. Radius 0 (word 11) gives the
 * strength everywhere; otherwise the actor must be nearer than the radius,
 * using the positions of the actor and of the volume (their attachments'
 * targets when attached), and the strength holds to half the radius and
 * falls to nothing at the edge; word 12 (the inner fraction) starts the fade
 * later (the same fade as ambience_message's message 0xc). The answer's
 * colour is then multiplied channel by channel by the actor's tint, kind 27
 * never gets below half white, and the colour and the intensity are turned
 * into light_current_colour, whose luminance goes to the actor. The offsets,
 * the arithmetic and the branch order are the words' (verified); the record
 * is a room ambient's shape, whose +0xc is the intensity the fade goes to. */
#include "light.h"
#include "actor_kind.h"
#include "maths.h"

void ambience_for_actor(Actor *actor, RoomAmbient *out)
{
    Actor *volume;

    out->colour = 0;
    out->intensity = 0.0f;
    out->radius = 0.0f;
    out->intensity2 = 0.0f;
    out->flags = 0;
    out->owner = 0;
    for (volume = kind_lists[KIND_AMBIENCE].first; volume != 0; volume = volume->next_of_kind) {
        AmbienceData *d = (AmbienceData *)(ACTOR_DATA(volume));
        RwV3d here, there;
        float radius, dist, t, intensity;
        int skip = 0;
        int i;

        if (!d->on)
            continue;
        if (d->target != -1 && actor_by_decl_index(d->target) != actor)
            continue;
        i = 0;
        do {
            if (d->skip_kinds[i] != 0 && d->skip_kinds[i] == actor->kind) {
                skip = 1;
                break;
            }
            if (d->skip_types[i] != 0 && d->skip_types[i] == actor->type) {
                skip = 1;
                break;
            }
            if (d->skip_actors[i] != -1 && actor_by_decl_index(d->skip_actors[i]) == actor) {
                skip = 1;
                break;
            }
            i++;
        } while (i < 4);
        if (skip)
            continue;
        radius = d->radius;
        if (radius == 0.0f) {
            out->intensity = d->intensity;
            out->colour = d->colour;
            out->radius = d->radius;
            break;
        }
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
        dist = vu0_distance(&here, &there);
        if (!(dist < radius))
            continue;
        t = dist + dist - radius;
        if (t < 0.0f)
            t = 0.0f;
        intensity = d->intensity;
        if (d->inner != 0.0f) {
            if (d->inner < t / radius)
                intensity = out->intensity2
                    + (intensity - out->intensity2) * ((radius - t) / (radius - radius * d->inner));
        } else {
            intensity = intensity + t / radius * (out->intensity2 - intensity);
        }
        out->intensity = intensity;
        out->colour = d->colour;
        out->radius = d->radius;
        break;
    }
    if (actor->kind == KIND_AMMO_CARTRIDGE && out->intensity < 0.5f) {
        out->intensity = 0.5f;
        out->intensity2 = 0.5f;
        out->colour = 0xffffff;
    }
    {
        unsigned int colour = (unsigned int)out->colour;
        unsigned int tint = actor->tint;
        int red = (int)((float)(((colour & 0xff0000) >> 16) * ((tint & 0xff0000) >> 16)) / 255.0f);
        int green = (int)((float)(((colour & 0xff00) >> 8) * ((tint & 0xff00) >> 8)) / 255.0f);
        int blue = (int)((float)((colour & 0xff) * (tint & 0xff)) / 255.0f);
        RwV3d lit;

        out->colour = (red & 0xff) << 16 | (green & 0xff) << 8 | (blue & 0xff);
        light_current_colour(&lit, out->colour, out->intensity);
        actor->tone_b = colour_luminance(lit.x, lit.y, lit.z);
    }
}
