/* bfg_eject_shell 0x106430: UNCHECKED (match_check.py: NO MATCH, 130 words differ, ours 165 words, original 165;
 * the
 * words, constants and calls are the original's, but the schedule and registers still differ: the early return's
 * epilogue load is duplicated into the branch's delay slot (the original fills it with the frame argument move), the
 * forward vector's first float is in $f0 where the original uses $f1, the negated right vector's three loads and its
 * shared y store are assigned and ordered differently, and the two shell->pos stores in the tail use stack-frame
 * offsets where the original keeps &shell->pos in a0; the duplicated word moves every later offset by one).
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

    frame = anim_find_frame_by_id(actor->anim, bone);
    if (frame == 0)
        return;
    frame_world_position(frame, &L.pos);

    memset(&L.t, 0, 52);
    if (actor->attach) {
        v = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        L.forward.x = v->x;
    } else {
        v = &actor->forward;
        L.forward.x = v->x;
    }
    L.forward.y = v->y;
    L.forward.z = v->z;
    if (actor->attach) {
        v = path_point_position(actor->attach);
        nz = -v->z;
        nx = -v->x;
        ny = -v->y;
        L.neg_right.z = nz;
        L.neg_right.x = nx;
    } else {
        v = &actor->right;
        nx = -v->x;
        nz = -v->z;
        ny = -v->y;
        L.neg_right.x = nx;
        L.neg_right.z = nz;
    }
    L.neg_right.y = ny;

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
    L.t.word1 = -1;
    L.t.word11 = -1;

    shell = actor_create(KIND_AMMO_CARTRIDGE, 0, &L.pos, actor->attach ? (void *)path_point_position(actor->attach) : (void *)&actor->right, &L.t, 0, 0);
    actor_change_model(shell, model);
    turn = angle * 2048.0f / 360.0f;
    actor_spin_x(shell, (int)turn);
    shell->flags |= 0x2000000;
    shell->pos.x = L.pos.x;
    shell->pos.y = L.pos.y;
    shell->pos.z = L.pos.z;
}
