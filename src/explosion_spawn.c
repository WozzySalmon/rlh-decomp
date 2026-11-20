/* explosion_spawn 0x1d6870: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 271 words, original 271;
 * ours sets the stack address argument in the call's delay slot where the original sets it before the call;
 * 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: the colour pointer is pinned to $6 so the growth copy lands in the call's delay slot.
 * Makes an explosion actor (kind 0x3d) at `pos` from a record on its own stack (colours, drift vectors, the actor and joint it follows), then starts the particles for its type: 0 a big blast (puff cloud, smoke, a flash actor), 1 and 2 a puff cloud, 3 a smoke streak and a small cloud, 4 debris along v3, 5 a particle burst. Returns the actor.
 * The record is followed on the stack by a matrix and a vector that actor_init copies along with it (256 bytes); the locals keep the original's order so those bytes are the same.
 * The record's zeroing and the two packed colour words are written in the original's order too: other orders give the same values but other instructions.
 * The switch's bodies are in the original's layout order, 4, 3, 0, 5, then 1 and 2. */
#include "ammo.h"
#include "actor_kind.h"
#include "creature.h"
#include "explosion.h"
#include "system.h"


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
    unsigned int ca_word;
    unsigned int cb_word;
    ExplosionData *d;
    RwV3d *base;
    Actor *actor;
    Actor *flash;

    F.colour_a = colour_a;
    F.colour_b = colour_b;
    memset(&F.data, 0, sizeof(F.data));
    matrix_identity(&F.matrix);
    /* the record's first sixteen bytes, in the original's order: +12, the +4 word, +8, +0 */
    F.data.template_type = 0;
    F.data.word_04 = -1;
    *(int *)&F.data.unknown_08[0] = 0;
    F.data.word_00 = 0;
    F.data.time = 0.0f;
    F.data.ramp = f13;
    if (type == 0) {
        F.data.lead = f13;
        F.data.ramp = f13 * 0.25f;
    } else {
        F.data.lead = 0.0f;
    }
    ca_word = ((unsigned char *)&F.colour_a)[2] + (((unsigned char *)&F.colour_a)[3] << 24);
    ca_word += (((unsigned char *)&F.colour_a)[0] << 16) + (((unsigned char *)&F.colour_a)[1] << 8);
    cb_word = ((unsigned char *)&F.colour_b)[2] + (((unsigned char *)&F.colour_b)[3] << 24);
    cb_word += (((unsigned char *)&F.colour_b)[0] << 16) + (((unsigned char *)&F.colour_b)[1] << 8);
    F.data.kind = type;
    F.data.drift.x = v1->x;
    F.data.drift.y = v1->y;
    F.data.drift.z = v1->z;
    F.data.drift2.x = v2->x;
    F.data.drift2.y = v2->y;
    F.data.drift2.z = v2->z;
    /* one packed word per colour, as the original stores them */
    *(unsigned int *)F.data.colour_a = ca_word;
    *(unsigned int *)F.data.colour_b = cb_word;
    F.data.life = life;
    F.data.flash = 0;
    F.data.source = source;
    F.data.joint = joint;
    if (source) {
        if (joint) {
            if (!actor_joint_world_position(source, joint, &F.p)) {
                base = source->attach ? actor_target_position(source->attach) : &source->pos;
                F.p.x = base->x;
                F.data.joint = 0;
                F.p.y = base->y;
                F.p.z = base->z;
            }
        } else {
            base = source->attach ? actor_target_position(source->attach) : &source->pos;
            F.p.x = base->x;
            F.p.y = base->y;
            F.p.z = base->z;
        }
        F.data.follow_pos.x = F.p.x;
        F.data.follow_pos.y = F.p.y;
        F.data.follow_pos.z = F.p.z;
    }
    actor = actor_create(KIND_EXPLOSION, 0, pos, &F.matrix, &F.data, 0, 0);
    switch (F.data.kind) {
    case 4:
        F.p.x = v3->x;
        F.p.y = v3->y;
        F.p.z = v3->z;
        explosion_debris_particles(actor, 20, &F.p, radius, radius * 0.25f);
        break;
    case 3: {
        /* nudge: the original sets the colour pointer ($6) before the call and the growth copy
         * ($f15) in its delay slot; plain C puts them the other way round. */
        unsigned char *colour = (unsigned char *)&F.colour_a;

        v1->x = v1->x * 0.0f;
        v1->y = v1->y * 0.0f;
        v1->z = v1->z * 0.0f;
        ((unsigned char *)&F.colour_a)[3] = 128;
        shot_smoke_streak(radius / 40.0f, life, 0.0f, radius, -128.0f / life, 0.25f, 0.25f, pos, v3, colour, (int)v1);
        explosion_puff_cloud_start(radius * 0.125f, actor, 5);
        break;
    }
    case 0:
        d = EXPLOSION(actor);
        explosion_puff_cloud_start(radius * 1.25f, actor, 10);
        explosion_smoke_puffs(actor, radius, F.data.lead);
        explosion_flash_setup(0xffffff, 2.5f, radius + radius);
        flash = actor_create(KIND_LIGHT, explosion_flash_record.type, pos, &F.matrix, &explosion_flash_record, 0, 0);
        d->flash = flash;
        ACTOR_FIELD(flash, int, 0x1c0) = 1;
        break;
    case 5:
        d = EXPLOSION(actor);
        F.p.x = 0.0f;
        F.p.y = 0.0f;
        F.p.z = 0.0f;
        memset(F.zero, 0, 16);
        d->burst = particle_burst_create(60, &F.p, F.zero, 51, 16, 4, 0.0f, 0.1f);
        break;
    case 1:
    case 2:
        explosion_puff_cloud_start(radius * 1.25f, actor, 10);
        break;
    default:
        break;
    }
    return actor;
}
