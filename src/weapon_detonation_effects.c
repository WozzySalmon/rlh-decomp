/* weapon_detonation_effects 0x14a7b0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the query
 * reads back the stored position (one load per component serves both stores), the mark block's cleared words are
 * zeroed, the owner is a conditional expression, and the up vector's middle word stores through its base).
 * A blast with no target: it makes the kind 0x35 actor on the floor below the shot (0.15 above
 * it, sized by its radius), then 2 to 5 smoke streaks at random spots around it (verified from the
 * disassembly; roles inferred).
 *
 * The locals are laid out as the original's frame: actor_init copies 256 bytes from the data block,
 * more than its 0x5c, so the words of the frame after it (saved registers) end up in the new actor.
 * The block sits at sp+0x20 and the frame is 0x140 bytes with every callee-saved register saved.
 *
 * The words the header keeps as byte blocks are written through casts: the original clears +0x14, +0x18,
 * +0x20, +0x28, +0x38 and +0x44 (verified). The up vector's middle word is the original's one store
 * through its base register (verified: 4(s3) at +0x1b4, sp-relative for x and z), so up is assigned and
 * only that word goes through it. */
#include "ammo.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "attach.h"
#include "collision.h"
#include "maths.h"
#include "rand.h"
#include "system.h"

/* Stays here: only the original's stack frame (offsets in the comments are its sp offsets). */
typedef struct DetonationFrame {
    RwV3d pos;                   /* +0x00 where the actor goes */
    float pad_0c;
    union {
        RwV3d query;             /* +0x10 the floor query's point */
        unsigned char colour[4]; /* +0x10 later the streaks' colour */
    } q;
    float pad_1c;
    DetonationMarkData data;     /* +0x20 */
    float pad_7c;
    RwV3d up;                    /* +0x80 the streaks' direction */
    float pad_8c;
    RwV3d spot;                  /* +0x90 a streak's position */
    float pad_9c;
} DetonationFrame;

void weapon_detonation_effects(Actor *actor)
{
    Ammo *ammo = (Ammo *)actor;
    AmmoRecord *r = &ammo->r;
    DetonationFrame F;
    RwV3d *p;
    RwV3d *up;
    int owner;
    int n;
    int i;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    F.pos.x = p->x;
    F.pos.y = p->y;
    F.pos.z = p->z;
    F.q.query.x = F.pos.x;
    F.q.query.y = F.pos.y;
    F.q.query.z = F.pos.z;
    owner = 0;
    F.pos.y = collision_floor_height_below(&F.q.query, 0, 10.0f) + 0.15f;

    memset(&F.data, 0, 0x5c);
    *(int *)&F.data.unknown_00[0x14] = 0;
    *(int *)&F.data.unknown_00[0x18] = 0;
    F.data.trigger_c = 0xff;
    *(int *)&F.data.alarm_radius[0] = 0;
    F.data.heat_radius = r->f2c;
    *(int *)&F.data.region[0] = 0;
    F.data.burn_count = (int)((float)r->w1c / 5.0f * 2.0f + 0.5f);
    F.data.burn_value = 11;
    F.data.lifetime = 1.0f;
    *(int *)&F.data.unknown_38[0] = 0;
    F.data.class_mask = 15;
    *(int *)&F.data.ramp_up[0] = 0;
    F.data.duration = 4.0f;
    owner = actor->attach ? (int)((Attach *)actor->attach)->parent : 0;

    actor_create(KIND_FIRE, 0, &F.pos, actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)&actor->right,
                 &F.data, owner, 0);

    F.q.colour[0] = 0;
    F.q.colour[2] = 0x80;
    F.q.colour[1] = 0x60;
    F.q.colour[3] = 0xff;
    up = &F.up;
    F.up.x = 0.0f;
    up->y = 1.0f;
    F.up.z = 0.0f;
    n = rand_int_range(2, 5);
    for (i = 0; i < n; i++) {
        float f = rand_float_range(0.25f, 0.75f);
        float size = r->f2c * f;
        int angle = rand_angle() & 0x7ff;

        F.spot.x = F.pos.x + cos_table[angle] * size * 0.5f;
        F.spot.y = F.pos.y;
        F.spot.z = F.pos.z + sin_table[angle] * size * 0.5f;
        shot_smoke_streak(size, 5.0f, 0.0f, 0.0f, (float)(-(int)F.q.colour[3]) / 5.0f, 0.0f, 0.5f, &F.spot, up, F.q.colour, 0);
    }
}
