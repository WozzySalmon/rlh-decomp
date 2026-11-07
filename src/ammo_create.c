/* ammo_create 0x14b6f8: makes a projectile actor (kind 0x13) of `type` at
 * `position`. Builds a cleared 0xcc-byte record with the type and a shape
 * code (110->115, 113->114, 114->122, 115->112, 116->123, 118->125,
 * 119->116, 129->127, 293->113, else 0) and hands it to actor_create. Type
 * 118 also sets the actor's +0x14 to 0.75. Returns the actor, 0 on failure. */
#include "ammo.h"

void *memset(void *s, int c, unsigned int n);
Actor *actor_create(int kind, int a1, RwV3d *pos, void *matrix, void *data, int a5, int a6);   /* 0x18b988 */

Actor *ammo_create(int type, RwV3d *position, void *matrix)
{
    /* actor_create copies more than the 0xcc bytes of the record (up to +0xf0
     * and past: verified, the actor's words +0x238..+0x258), so the words after
     * it must be unwritten stack, as the original's are; hence the padding. */
    struct { AmmoRecord rec; char unknown_cc[0x34]; } frame;
    Actor *actor;
    float scale = 0.0f;

    memset(&frame.rec, 0, AMMO_RECORD_SIZE);
    frame.rec.type = type;
    switch (type) {
    case 110: frame.rec.shape = 115; break;
    case 113: frame.rec.shape = 114; break;
    case 114: frame.rec.shape = 122; break;
    case 115: frame.rec.shape = 112; break;
    case 116: frame.rec.shape = 123; break;
    case 118: frame.rec.shape = 125; scale = 0.75f; break;
    case 119: frame.rec.shape = 116; break;
    case 129: frame.rec.shape = 127; break;
    case 293: frame.rec.shape = 113; break;
    default: frame.rec.shape = 0; break;
    }
    actor = actor_create(0x13, type, position, matrix, &frame.rec, 0, 0);
    if (actor && 0.0f < scale)
        actor->model_scale = scale;
    return actor;
}
