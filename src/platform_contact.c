/* platform_contact 0x1ceda8: the platform's contact hook for `rider`, an
 * actor touching it. While the platform travels, platform_keep_inside
 * decides where the rider goes and the rider is moved there. While it is
 * idle, the rider is a rider (flags2 bit 8 set) when its feet are no lower
 * than the platform's position less its body step and no higher than the
 * platform's top + 1, and its circle meets the platform's turned footprint
 * (0.1 margin); else the bit is cleared (verified, the port's notes). */
#include "platform.h"
#include "body.h"
#include "collision.h"
#include "water.h"

void platform_contact(Actor *platform, Actor *rider)
{
    PlatformData *d = PLATFORM(platform);
    Body *platform_body = platform->body;
    Body *rider_body = rider->body;
    RwV3d centre, here, size, moved;
    int was_rider;
    int inside;

    centre = *(platform->attach ? actor_target_position(platform->attach) : &platform->pos);
    here = *(rider->attach ? actor_target_position(rider->attach) : &rider->pos);
    size.x = platform->box_size_x;
    size.y = platform->height + 1.0f;
    size.z = platform->box_size_z;
    was_rider = (rider->flags2 >> 3) & 1;

    if (d->moving) {
        if (platform_keep_inside(rider, platform_body->frame, &centre, &size, was_rider, &moved,
                                 d->margin_x, d->margin_z))
            actor_move_body(rider, &moved);
        return;
    }

    if (here.y + rider_body->step < centre.y) {
        inside = 0;
    } else if (centre.y + size.y < here.y) {
        inside = 0;
    } else {
        XzPoint circle, rect, axis_x, axis_z, half, push;
        float depth;
        RwMatrix *m = platform_body->frame;

        circle.x = here.x;
        circle.z = here.z;
        rect.x = centre.x;
        rect.z = centre.z;
        axis_x.x = m->right.x;
        axis_x.z = m->right.z;
        axis_z.x = m->at.x;
        axis_z.z = m->at.z;
        half.x = platform->box_size_x * 0.5f;
        half.z = platform->box_size_z * 0.5f;
        inside = collision_circle_oriented_rect_push(&circle, &rect, &axis_x, &axis_z, &half, &push,
                                                     &depth, 0.1f) == 1;
    }
    if (inside != was_rider) {
        if (inside)
            rider->flags2 |= 8;
        else
            rider->flags2 &= ~8;
    }
}
