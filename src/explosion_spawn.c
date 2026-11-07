/* explosion_spawn 0x1d6870: makes an explosion actor (kind 0x3d) at `pos` from a record on its own stack (colours, drift vectors, the actor and joint it follows), then starts the particles for its type: 0 a big blast (puff cloud, smoke, a flash actor), 1 and 2 a puff cloud, 3 a smoke streak and a small cloud, 4 debris along v3, 5 a particle burst. Returns the actor.
 * The record is followed on the stack by a matrix and a vector that actor_init copies along with it (256 bytes); the locals keep the original's order so those bytes are the same. */
#include "creature.h"
#include "explosion.h"
#include "system.h"

void matrix_identity(RwMatrix *m);   /* 0x1b7888 */
RwV3d *actor_target_position(void *attach);   /* 0x1929b8 */
void shot_smoke_streak(float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                       RwV3d *position, RwV3d *direction, unsigned char *colour, RwV3d *velocity);   /* 0x1df3f8 */
void *memset(void *dst, int value, unsigned int size);   /* 0x28c468 */

Actor *explosion_spawn(float radius, float f13, float life, RwV3d *pos, int type, RwV3d *v1, RwV3d *v2,
                       unsigned int colour_a, unsigned int colour_b, RwV3d *v3, Actor *source, int joint)
{
    /* One block, so the frame is the original's: the two colours in 16-byte slots, the record,
     * the matrix, a vector and a 16-byte zero colour (sp+0 .. sp+240). */
    struct {
        unsigned int colour_a;
        char pad_a[12];
        unsigned int colour_b;
        char pad_b[12];
        ExplosionData data;
        RwMatrix matrix;
        RwV3d p;
        float pad_p;
        float zero[4];
    } F;
    Actor *actor;

    F.colour_a = colour_a;
    F.colour_b = colour_b;
    memset(&F.data, 0, sizeof(F.data));
    matrix_identity(&F.matrix);
    F.data.word_00 = 0;
    F.data.word_04 = -1;
    F.data.life = life;
    if (type == 0) {
        F.data.lead = f13;
        F.data.ramp = f13 * 0.25f;
    } else {
        F.data.lead = 0.0f;
        F.data.ramp = f13;
    }
    F.data.colour_a[0] = ((unsigned char *)&F.colour_a)[2];
    F.data.colour_a[1] = ((unsigned char *)&F.colour_a)[1];
    F.data.colour_a[2] = ((unsigned char *)&F.colour_a)[0];
    F.data.colour_a[3] = ((unsigned char *)&F.colour_a)[3];
    F.data.colour_b[0] = ((unsigned char *)&F.colour_b)[2];
    F.data.colour_b[1] = ((unsigned char *)&F.colour_b)[1];
    F.data.colour_b[2] = ((unsigned char *)&F.colour_b)[0];
    F.data.colour_b[3] = ((unsigned char *)&F.colour_b)[3];
    F.data.drift = *v1;
    F.data.drift2 = *v2;
    F.data.kind = type;
    F.data.source = source;
    F.data.joint = joint;
    if (source) {
        if (joint) {
            if (!actor_joint_world_position(source, joint, &F.p)) {
                RwV3d *base = &source->pos;

                if (source->attach)
                    base = actor_target_position(source->attach);
                F.data.joint = 0;
                F.p = *base;
            }
        } else {
            RwV3d *base = &source->pos;

            if (source->attach)
                base = actor_target_position(source->attach);
            F.p = *base;
        }
        F.data.follow_pos = F.p;
    }
    actor = actor_create(61, 0, pos, &F.matrix, &F.data, 0, 0);
    switch (type) {
    case 0:
        explosion_puff_cloud_start(radius * 1.25f, actor, 10);
        explosion_smoke_puffs(actor, radius, F.data.lead);
        explosion_flash_setup(0xffffff, 2.5f, radius + radius);
        EXPLOSION(actor)->flash = actor_create(17, explosion_flash_record.type, pos, &F.matrix,
                                               &explosion_flash_record, 0, 0);
        ACTOR_FIELD(EXPLOSION(actor)->flash, int, 0x1c0) = 1;
        break;
    case 1:
    case 2:
        explosion_puff_cloud_start(radius * 1.25f, actor, 10);
        break;
    case 3:
        v1->x = v1->x * 0.0f;
        v1->y = v1->y * 0.0f;
        v1->z = v1->z * 0.0f;
        ((unsigned char *)&F.colour_a)[3] = 128;
        shot_smoke_streak(radius / 40.0f, life, 0.0f, radius, -128.0f / life, 0.25f, 0.25f, pos, v3, (unsigned char *)&F.colour_a, v1);
        explosion_puff_cloud_start(radius * 0.125f, actor, 5);
        break;
    case 4:
        F.p = *v3;
        explosion_debris_particles(actor, 20, &F.p, radius, radius * 0.25f);
        break;
    case 5:
        F.p.x = 0.0f;
        F.p.y = 0.0f;
        F.p.z = 0.0f;
        memset(F.zero, 0, 16);
        EXPLOSION(actor)->burst = particle_burst_create(60, &F.p, F.zero, 51, 16, 4, 0.0f, 0.1f);
        break;
    default:
        break;
    }
    return actor;
}
