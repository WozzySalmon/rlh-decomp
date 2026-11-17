/* bfg_eject_shell 0x106430: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 165 words, original 165; only the negated right vector's block: its y load sits one slot after the z negate where the original loads all three components first, and the else arm's x and z components are in $f1/$f0 where the original has $f0/$f1, their negates and stores following).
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

typedef struct ShellFrame {
    RwV3d pos;              /* +0x00 */
    char unknown_0c[0x04];
    struct {
        int word0;
        int word1;              /* -1 */
        int word2, word3, word4;
        float velocity_x;       /* +0x14 */
        float velocity_y;       /* +0x18 */
        float velocity_z;       /* +0x1c */
        float word8;
        float spin;             /* +0x24 */
        float floor_height;     /* +0x28 */
        int word11;             /* -1 */
        int model_id;           /* +0x30 */
    } t;                        /* cleared (0x34 bytes) at +0x10 */
    char unknown_44[0x0c];
    RwV3d forward;          /* +0x50 */
    char unknown_5c[0x04];
    RwV3d neg_right;        /* +0x60 */
    char unknown_6c[0x04];
    RwV3d probe;            /* +0x70 */
    char unknown_7c[0x04];
} ShellFrame;

void bfg_eject_shell(Actor *actor, int model, int bone)
{
    ShellFrame L;
    void *frame;
    Actor *shell;
    RwV3d *v;
    float turn, angle;
    float nz, nx, ny;
    RwV3d *p;
    register float x __asm__("$f1");   /* nudge: the forward vector's x, which the original keeps in $f1 across
                                        * the arms' merge (nothing else moved it there; bfg_fire_shot pins it too) */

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
        /* load all three, then negate each in place (the original's lwc1 x3, neg.s x3, then the stores) */
        nz = v->z;
        nx = v->x;
        ny = v->y;
        nz = -nz;
        nx = -nx;
        ny = -ny;
        L.neg_right.z = nz;
        L.neg_right.x = nx;
    } else {
        v = &actor->right;
        nx = v->x;
        nz = v->z;
        ny = v->y;
        nx = -nx;
        nz = -nz;
        ny = -ny;
        L.neg_right.x = nx;
        L.neg_right.z = nz;
    }
    L.neg_right.y = ny;
    /* a barrier: without it the scheduler moves the next block's 0.5/-0.5 constants above this store, and the
     * original has the store first (9 words of the function's 16 left come from that) */
    __asm__ volatile("" ::: "memory");

    angle = 0.0f;
    L.t.velocity_x = (L.neg_right.x + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;
    L.t.velocity_y = (L.neg_right.y + rand_float_range(1.5f, 2.5f)) * TICK;
    L.t.velocity_z = (L.neg_right.z + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;
    L.t.word8 = angle;
    L.t.spin = rand_float_range(-15.0f, 15.0f);
    L.probe.x = L.pos.x;
    L.probe.y = L.pos.y;
    L.probe.z = L.pos.z;
    L.t.floor_height = collision_floor_height_below(&L.probe, 0, 10.0f);
    L.t.word11 = -1;                /* emitted in this order: the original stores +0x3c before +0x14 */
    L.t.word1 = -1;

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
