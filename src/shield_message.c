/* shield_message 0x130180: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 189 words, original 189; the
 * actor is kept in t0 where the original has t1, and the two argument moves before one call are in the other
 * order; 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the function ends in one shared return 1 (the cases break out of the switch, the default returns
 * 0) and case 33 keeps its two calls in if/else arms.
 * The shield's messages (verified: disassembly; roles inferred from the port's note and the data offsets). Data block (+0x168):
 * +0x18 maximum strength, +0x2c current strength, +0x28 a float copied to +0x34 while the strength is above 0 (else +0x34
 * is 0), +0x38 the owner actor, found by shield_update. Message 10 (damage; data[1] is the damage type): with no strength left it
 * passes the message on to the owner (called with four arguments: the original sets no fifth, a cast here); otherwise, when the
 * type counts (shield_type_counts) and an owner exists, it takes 1 strength and flashes the shield at the hit: the direction
 * from the owner to the sender, 2.0 long, raised by half the owner's height (actor +0x144), taken into the owner's local space through
 * the inverse of its matrix, handed to shield_flash. Message 33 (a recharge of data points) adds to the strength up to the
 * maximum and answers the sender with message 34, or 35 when it was already full. Message 114 answers a query in *data:
 * 0 -> strength < 1 (used up), 1 -> the +0x34 float <= 0, 7 -> strength < maximum; any other query is refused (0). Messages
 * 10, 33 and 114 answer 1, others 0. */
#include "gameplay.h"
#include "attach.h"
#include "joint_pose.h"
#include "maths.h"
#include "renderware.h"
#include "shield.h"

OWN(0x40f6ec, float shield_hit_distance);   /* 2.0 */
OWN(0x40f6f0, float shield_flash_b);        /* 1.0 */
OWN(0x40f6f4, float shield_flash_a);        /* 8.0 */
OWN(0x40f6f8, float shield_flash_c);        /* 2.3 */

#define STRENGTH (*(int *)(d + 0x2c))
#define MAX (*(int *)(d + 0x18))
#define ACTOR_WORLD_POS(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

int shield_message(Actor *self, Actor *sender, int message, void *data, void *reply)
{
    Actor *actor = self;   /* the original keeps the actor in t1 throughout (verified: disassembly) */
    char *d = ACTOR_DATA(actor);
    Actor *owner;
    RwV3d vec;
    RwV3d dir;
    RwV3d tmp;
    RwMatrix inverse;
    RwMatrix world;
    float dx, dy, dz;
    RwV3d *from;
    RwV3d *to;

    switch (message) {
    case MSG_HIT:
        if (STRENGTH > 0) {
            if (!shield_type_counts(((int *)data)[1]))
                return 1;
            owner = *(Actor **)(d + 0x38);
            if (!owner)
                return 1;
            if (--STRENGTH > 0)
                *(float *)(d + 0x34) = *(float *)(d + 0x28);
            else
                *(int *)(d + 0x34) = 0;
            from = ACTOR_WORLD_POS(sender);
            to = ACTOR_WORLD_POS(owner);
            dx = from->x - to->x;
            dy = from->y - to->y;
            dz = from->z - to->z;
            dir.x = dx;
            dir.y = dy;
            dir.z = dz;
            vec3_normalize_unguarded(&dir);
            dir.x *= shield_hit_distance;
            dir.y *= shield_hit_distance;
            dir.z *= shield_hit_distance;
            tmp = dir;
            vec = tmp;
            vec.y += owner->height * 0.5f;
            frame_copy_matrix(&world, owner->attach ? path_point_position(owner->attach) : (RwMatrix *)&owner->right);
            RwMatrixInvert(&inverse, &world);
            RwV3dTransformVectors(&vec, &vec, 1, &inverse);
            shield_flash(*(Actor **)(d + 0x38), &vec, shield_flash_a, shield_flash_b, shield_flash_c);
        } else if (*(Actor **)(d + 0x38)) {
            ((int (*)(Actor *, Actor *, int, int))actor_send_message)(*(Actor **)(d + 0x38), sender, 10, (int)data);
        }
        return 1;
    case MSG_HEAL:
        if (STRENGTH < MAX) {
            STRENGTH = STRENGTH + (int)data < MAX ? STRENGTH + (int)data : MAX;
            actor_send_message(sender, actor, 34, 0, 0);
        } else {
            actor_send_message(sender, actor, 35, 0, 0);
        }
        break;
    case MSG_QUERY_STATE:
        switch (*(int *)data) {
        case 0:
            *(int *)data = STRENGTH < 1;
            break;
        case 1:
            *(int *)data = *(float *)(d + 0x34) <= 0.0f;
            break;
        case 7:
            *(int *)data = STRENGTH < MAX;
            break;
        default:
            return 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
