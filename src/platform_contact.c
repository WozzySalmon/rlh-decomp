/* platform_contact 0x1ceda8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the original frame
 * and schedule come from field-wise copies of the dead last positions and push result, an x-then-z matrix row
 * inline, an address local for the depth out argument, and a 32-bit spelling of the fifth call argument).
 * The platform's contact hook for `rider`, an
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

/* The original's dead copies of the two actors' last positions, the push
 * result and an unused vector keep its stack frame, so keep them here. */
static __inline__ void copy_vector(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

/* The matrix rows are copied field by field, x then z. */
static __inline__ void copy_xz(XzPoint *to, RwV3d *from)
{
    float x = from->x;
    float z = from->z;
    to->x = x;
    to->z = z;
}

void platform_contact(Actor *platform, Actor *rider)
{
    PlatformData *d = PLATFORM(platform);
    Body *platform_body = platform->body;
    Body *rider_body = rider->body;
    RwV3d centre, here, platform_was, rider_was, pushed, spare, size, moved;
    RwV3d *p;
    RwMatrix *m;
    int flags, was_rider, inside;
    long arg_rider;
    float depth, *depth_p;   /* the depth out argument, built before the feet tests */

    p = platform->attach ? actor_target_position(platform->attach) : &platform->pos;
    centre.x = p->x;
    centre.y = p->y;
    centre.z = p->z;
    p = rider->attach ? actor_target_position(rider->attach) : &rider->pos;
    here.x = p->x;
    here.y = p->y;
    here.z = p->z;
    copy_vector(&platform_was, &platform->last_pos);
    copy_vector(&rider_was, &rider->last_pos);
    copy_vector(&size, (RwV3d *)&platform->box_size_x);
    size.y = size.y + 1.0f;
    flags = rider->flags2;
    was_rider = flags >> 3;
    arg_rider = was_rider;
    was_rider = was_rider & 1;

    if (d->moving) {
        /* The fifth argument is the same bit as was_rider, spelled as a 32-bit
         * expression so the call does not sign-extend it. */
        if (platform_keep_inside(rider, platform_body->frame, &centre, &size, (int)(flags >> 3) & 1, &moved,
                                 d->margin_x, d->margin_z))
            actor_move_body(rider, &moved);
        return;
    }

    m = platform_body->frame;
    depth_p = &depth;
    moved.x = centre.x;
    moved.y = centre.y;
    moved.z = centre.z;
    if (here.y + rider_body->step < centre.y) {
        inside = 0;
    } else if (centre.y + size.y < here.y) {
        inside = 0;
    } else {
        XzPoint push, circle, rect, axis_x, axis_z, half, extent;

        circle.x = here.x;
        circle.z = here.z;
        rect.x = centre.x;
        rect.z = centre.z;
        copy_xz(&axis_x, &m->right);
        copy_xz(&axis_z, &m->at);
        half.x = size.x * 0.5f;
        half.z = size.z * 0.5f;
        extent.x = size.x;
        extent.z = size.z;
        if (collision_circle_oriented_rect_push(&circle, &rect, &axis_x, &axis_z, &half, &push,
                                                depth_p, 0.1f) == 1) {
            inside = 1;
            pushed.x = push.x;
            pushed.y = 0.0f;
            pushed.z = push.z;
        } else {
            inside = 0;
        }
    }
    if (inside != was_rider) {
        if (inside)
            rider->flags2 |= 8;
        else
            rider->flags2 &= ~8;
    }
}
