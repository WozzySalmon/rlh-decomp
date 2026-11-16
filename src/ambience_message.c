/* ambience_message 0x128780: messages 1 and 2 switch an ambience volume on
 * and off; a room-wide one (radius 0, no target) sets or restores the room
 * ambient. Message 0xc asks what this volume gives the sender: when the
 * sender is within the radius and the radius is smaller than the best so
 * far, fills in the colour, an intensity faded towards the edge, and the
 * radius. Returns 1 for those, else 0. */
#include "light.h"
#include "maths.h"

int ambience_message(Actor *actor, Actor *sender, int message, AmbienceQuery *query)
{
    AmbienceData *d = (AmbienceData *)(ACTOR_DATA(actor));
    RoomAmbient ambient;
    RwV3d p1, p2;
    Actor *target;
    float radius, dist, t, intensity;

    if ((unsigned int)(message - 1) < 2) {
        d->on = message == MSG_START;
        if (d->radius == 0.0f && d->target == -1) {
            if (d->on) {
                ambient.colour = d->colour;
                ambient.intensity = d->intensity;
                ambient.radius = 20.0f;
                ambient.intensity2 = d->intensity;
                ambient.flags = d->flags;
                ambient.owner = actor;
                set_room_ambient(&ambient);
            } else {
                set_room_ambient(&default_room_ambient);
            }
        }
        return 1;
    }
    if (message != 0xc)
        return 0;
    if (!d->on)
        return 1;
    radius = d->radius;
    if (!(0.0f < radius))
        return 1;
    if (d->target != -1) {
        target = actor_by_decl_index(d->target);
        if (target != sender)
            return 1;
        radius = d->radius;
    }
    p1 = *(sender->attach ? actor_target_position(sender->attach) : &sender->pos);
    p2 = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    dist = vu0_distance(&p1, &p2);
    if (!(dist < radius))
        return 1;
    if (!(d->radius < query->radius))
        return 1;
    t = dist + dist - radius;
    if (t < 0.0f)
        t = 0.0f;
    intensity = d->intensity;
    if (d->inner != 0.0f) {
        if (d->inner < t / radius)
            intensity = query->outside_intensity
                + (intensity - query->outside_intensity) * ((radius - t) / (radius - radius * d->inner));
    } else {
        intensity = intensity + t / radius * (query->outside_intensity - intensity);
    }
    query->intensity = intensity;
    query->colour = d->colour;
    query->radius = d->radius;
    return 1;
}
