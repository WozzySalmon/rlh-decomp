/* bfg_eject_shell 0x106430: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Throws a spent shell casing from the model frame with id `bone` (BFG state 4's shotgun recoil passes model 120, bone
 * 14): makes a kind 0x1b actor with a random velocity (the actor's negated right axis plus a random vector, 1/30 per
 * update), a random spin of -15 to 15, the floor height 10 below the frame, and gives it `model`, a quarter turn of 0
 * about X and the moved flag at the frame's position. Same record as weapon_eject_shell (verified: disassembly;
 * roles inferred). Does nothing when the actor has no such frame. */
#include "bfg.h"
#include "actor_kind.h"
#include "attach.h"
#include "actor_create.h"
#include "collision.h"
#include "rand.h"
#include "system.h"

#define TICK 0.03333333507180214f   /* 1/30 */

/* *d = -*s: the three loads first, then the negations and the stores (as in weapon_eject_shell). */
static __inline__ void v3neg_copy(RwV3d *d, RwV3d *s)
{
    float x = s->x;
    float y = s->y;
    float z = s->z;

    d->z = -z;
    d->x = -x;
    d->y = -y;
}

typedef struct ShellFrame {
    RwV3d pos;              /* +0x00 */
    char pad_0c[0x04];          /* +0x0c the vector's unused fourth word */
    struct {
        int model;              /* +0x00 CartridgeRecord's model word, left 0; the model is set after (inferred) */
        int section;            /* +0x04 -1: the world section, none yet (verified) */
        int unknown_08;         /* +0x08 0 */
        int template_type;      /* +0x0c 0: the actor's type, the type argument being 0 */
        int unknown_10;         /* +0x10 0 */
        float velocity_x;       /* +0x14 */
        float velocity_y;       /* +0x18 */
        float velocity_z;       /* +0x1c */
        float word8;            /* +0x20 0; ammo_cartridge_update does not read it (verified) */
        float spin;             /* +0x24 */
        float floor_height;     /* +0x28 */
        int bounces;            /* +0x2c -1: CartridgeRecord.bounces, negative is a delay counted up to 0 before it
                                 * falls (verified: ammo_cartridge_update) */
        int sound;              /* +0x30 CartridgeRecord.sound, played at the first bounce (verified:
                                 * ammo_cartridge_update) */
    } t;                        /* cleared (0x34 bytes) at +0x10 */
    char pad_44[0x0c];          /* +0x44 alignment before the 16-byte vector at +0x50, never written (verified) */
    RwV3d forward;          /* +0x50 */
    char pad_5c[0x04];          /* +0x5c the vector's unused fourth word */
    RwV3d neg_right;        /* +0x60 */
    char pad_6c[0x04];          /* +0x6c the vector's unused fourth word */
    RwV3d probe;            /* +0x70 */
    char pad_7c[0x04];          /* +0x7c the vector's unused fourth word */
} ShellFrame;

void bfg_eject_shell(Actor *actor, int model, int bone)
{
    ShellFrame L;
    void *frame;
    Actor *shell;
    RwV3d *v;
    float turn, angle;
    RwV3d *p;
    float x;   /* the forward vector's x */

    frame = anim_find_frame_by_id(actor->anim, bone);
    if (frame == 0)
        return;
    frame_world_position(frame, &L.pos);

    memset(&L.t, 0, 52);
    if (actor->attach) {
        v = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        x = v->x;
    } else {
        v = &actor->forward;
        x = v->x;
    }
    L.forward.x = x;
    L.forward.y = v->y;
    L.forward.z = v->z;
    if (actor->attach) {
        v = path_point_position(actor->attach);
        v3neg_copy(&L.neg_right, v);
    } else {
        v = &actor->right;
        v3neg_copy(&L.neg_right, v);
    }

    x = (L.neg_right.x + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;  /* nudge: x reused, set before angle */
    angle = 0.0f;
    L.t.velocity_x = x;
    L.t.velocity_y = (L.neg_right.y + rand_float_range(1.5f, 2.5f)) * TICK;
    L.t.velocity_z = (L.neg_right.z + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;
    L.t.word8 = angle;
    L.t.spin = rand_float_range(-15.0f, 15.0f);
    L.probe.x = L.pos.x;
    L.probe.y = L.pos.y;
    L.probe.z = L.pos.z;
    L.t.floor_height = collision_floor_height_below(&L.probe, 0, 10.0f);
    L.t.bounces = -1;                /* emitted in this order: the original stores +0x3c before +0x14 */
    L.t.section = -1;

    shell = actor_create(KIND_AMMO_CARTRIDGE, 0, &L.pos, actor->attach ? (void *)path_point_position(actor->attach) : (void *)&actor->right, &L.t, 0, 0);
    actor_change_model(shell, model);
    turn = angle * 2048.0f / 360.0f;
    actor_spin_x(shell, (int)turn);
    shell->flags |= 0x2000000;
    /* the original stores x from the shell's base (144(s0)) but y and z through &shell->pos in a0, so the
     * address is taken for the last two stores only */
    p = &shell->pos;
    shell->pos.x = L.pos.x;
    p->y = L.pos.y;
    p->z = L.pos.z;
}
