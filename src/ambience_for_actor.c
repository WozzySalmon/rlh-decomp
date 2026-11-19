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
 * is a room ambient's shape, whose +0xc is the intensity the fade goes to.
 *
 * NO MATCH (match_check.py, 2026-11-19; see the commit for the count). What the original's shape needed (each
 * verified by match_check): the three skip lists as pointers set at the top of the loop body and tested in one
 * condition joined by ||, the actor's field on the left; the radius-0 case as the else of "radius != 0"; the
 * answer's zero stores in the original's order; the distance copied into one aligned block with the root through
 * v0 (below); the tint product on ints, the channels summed. Still different (open): the original keeps the
 * block's address in a saved register and stores the copies through it (ours stores them at stack offsets), and
 * gives the skip flag and the -1 caller-saved registers kept across the call by sq/lq; it also reads the colour
 * and tint words whole where ours reads two bytes (lbu); and it loads the list head after two of the six zero
 * stores of the answer (ours first). */
#include "light.h"
#include "actor_kind.h"
#include "maths.h"

/* The distance from a to b on VU0 with both copied into one 32-byte aligned
 * block and the root moved through v0 ($2), as the original does here
 * (verified in its words). */
static __inline__ float ambience_distance(RwV3d *a, RwV3d *b)
{
    float t[8] __attribute__((aligned(16)));
    float r;

    t[0] = a->x; t[1] = a->y; t[2] = a->z;
    t[4] = b->x; t[5] = b->y; t[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(t), "r"(t + 4) : "$2", "memory");
    return r;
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
        float radius, dist, t, intensity;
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
            dist = ambience_distance(&here, &there);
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
        unsigned int colour = out->colour;
        unsigned int tint = actor->tint;
        int cg = (colour & 0xff00) >> 8, tg = (tint & 0xff00) >> 8;
        int cr = (colour & 0xff0000) >> 16, tr = (tint & 0xff0000) >> 16;
        int cb = colour & 0xff, tb = tint & 0xff;
        int green = (int)((float)(cg * tg) / 255.0f);
        int red = (int)((float)(cr * tr) / 255.0f);
        int blue = (int)((float)(cb * tb) / 255.0f);
        RwV3d lit;

        out->colour = (blue & 0xff) + ((green & 0xff) << 8) + ((red & 0xff) << 16);
        light_current_colour(&lit, out->colour, out->intensity);
        actor->tone_b = colour_luminance(lit.x, lit.y, lit.z);
    }
}
