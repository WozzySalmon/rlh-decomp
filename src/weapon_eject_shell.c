/* weapon_eject_shell 0x147d60: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 213 words, original 213;
 * the facing vector's x is in f0 where the original has f1, in both arms; 2026-11-20: was a forced match, its
 * register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the weapon's data block is
 * one base (ACTOR_DATA) for every field it reads and mode_flags is read again at each test, the forward row's x is
 * copied in each attach arm and the right row is negated through a helper that keeps its three loads apart from
 * the negations and the stores (so the second arm's y store is the shared tail), the model id is an if/else of two
 * stores, the shell's position is written through one base pointer, and the forward x's copy is pinned to $f1.
 * A shot throws a spent shell casing. At the
 * weapon's ejection frame (model frame 9 when mode_flags is negative, then
 * frame 3) it makes a kind 0x1b actor with a random velocity (mostly along
 * the weapon's negated right axis), a random spin and the floor height 10
 * below, in the model 0x75 / 0x76 / 0x77 the weapon calls for, tilted about
 * X. The template record handed to actor_create is only written in part,
 * as in the original (the rest is whatever the stack held; the checker
 * clears it).
 *
 * The original picks the forward row (the path point's `at`, or the
 * actor's forward) and the right row (the path point's `right` row, or the
 * actor's right) with two separate attach tests, and calls
 * path_point_position for each; the two rows are copied member by member,
 * never as a block. `angle` is not set on every path: the original reads
 * $f23 there, the caller's value (its prologue saves $f23 for that). */
#include "attach.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "weapon.h"
#include "collision.h"
#include "rand.h"
#include "actor.h"


#define TICK 0.03333333507180214f   /* 1/30 */

/* The weapon's data block at actor +0x168, the words this function reads
 * (offsets from the block; the Weapon member's offset in the comment). */
typedef struct ShellData {
    char unknown_00[0x0c];
    int kind;                    /* +0x0c kind (+0x174) */
    char unknown_10[0x1c - 0x10];
    unsigned int mode_flags;     /* +0x1c mode_flags (+0x184) */
    char unknown_20[0x50 - 0x20];
    int shell_kind;              /* +0x50 shell_kind (+0x1b8) */
    char unknown_54[0x80 - 0x54];
    int shell_kind_alt;          /* +0x80 shell_kind_alt (+0x1e8) */
} ShellData;

/* (Stays here: the function's own stack frame, not game data.) The local frame of the original, in one record because actor_create
 * copies 0xcc bytes from `template` and so reads past it (verified: the
 * words after the cleared 0x34 are the forward axis at +0x40, the negated
 * right axis at +0x50 and the floor probe's copy of the position at +0x60,
 * then the original's saved registers; the layout and register use
 * below are kept so those words match). The pads are never written. */
typedef struct ShellFrame {
    RwV3d pos;              /* +0x00 the ejection frame's world position */
    char unknown_0c[0x04];
    struct {
        int word0;
        int word1;              /* -1 */
        int word2, word3, word4;
        float velocity_x;       /* +0x14 */
        float velocity_y;       /* +0x18 */
        float velocity_z;       /* +0x1c */
        int word8;
        float spin;             /* +0x24 random -15..15 */
        float floor_height;     /* +0x28 floor 10 below the shell */
        int word11;             /* -1 */
        int model_id;           /* +0x30 527 or 531 (inferred: a model / sound id) */
    } t;                        /* cleared (0x34 bytes) at +0x10 */
    char unknown_44[0x0c];
    RwV3d forward;          /* +0x50 */
    char unknown_5c[0x04];
    RwV3d neg_right;        /* +0x60 */
    char unknown_6c[0x04];
    RwV3d probe;            /* +0x70 */
    char unknown_7c[0x04];
} ShellFrame;

/* *d = *s, member by member (a struct assignment would use ldl/ldr). */
static __inline__ void v3copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* *d = -*s: the three loads first, then the negations and the stores, as
 * the original's code has them. */
static __inline__ void v3neg_copy(RwV3d *d, RwV3d *s)
{
    float x = s->x;
    float y = s->y;
    float z = s->z;

    d->z = -z;
    d->x = -x;
    d->y = -y;
}

void weapon_eject_shell(Weapon *weapon)
{
    Actor *actor = &weapon->actor;
    ShellData *data = (ShellData *)ACTOR_DATA(actor);
    ShellFrame L;
    void *frame;
    Actor *shell;
    RwV3d *v;
    float angle;
    /* nudge: the original keeps the forward x's copy in $f1; the same
     * load and store with a plain local come out in $f0. */
    float fx;
    RwV3d *pos;
    int model;

    frame = 0;
    if ((int)data->mode_flags < 0)
        frame = anim_find_frame_by_id(actor->anim, 9);
    if (!frame) {
        frame = anim_find_frame_by_id(actor->anim, 3);
        if (!frame)
            return;
    }
    frame_world_position(frame, &L.pos);

    if (actor->attach) {
        v = &((RwMatrix *)path_point_position(actor->attach))->at;
        fx = v->x;
    } else {
        v = &actor->forward;
        fx = v->x;
    }
    L.forward.x = fx;
    L.forward.y = v->y;
    L.forward.z = v->z;

    if (actor->attach) {
        v = (RwV3d *)path_point_position(actor->attach);
        v3neg_copy(&L.neg_right, v);
    } else {
        v = &actor->right;
        v3neg_copy(&L.neg_right, v);
    }

    memset(&L.t, 0, 52);
    L.t.velocity_x = (L.neg_right.x + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;
    L.t.velocity_y = (L.neg_right.y + rand_float_range(1.5f, 2.5f)) * TICK;
    L.t.velocity_z = (L.neg_right.z + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;
    L.t.word8 = 0;
    L.t.spin = rand_float_range(-15.0f, 15.0f);
    v3copy(&L.probe, &L.pos);
    L.t.floor_height = collision_floor_height_below(&L.probe, 0, 10.0f);
    L.t.word11 = -1;
    L.t.word1 = -1;

    if ((int)data->mode_flags >= 0) {
        if (data->mode_flags & 0x20) {
            if (data->shell_kind == 0x71) {
                model = 0x77;
                angle = 0.0f;
            } else {
                angle = 90.0f;
                model = 0x75;
            }
        } else if (data->kind == 0x124) {
            model = 0x76;
            angle = 0.0f;
        } else {
            angle = 90.0f;
            model = 0x75;
        }
    } else if (data->mode_flags & 0x40) {
        model = (data->shell_kind_alt == 0x71) ? 0x77 : 0x75;
    } else {
        model = (data->kind == 0x124) ? 0x76 : 0x75;
    }
    if (model == 0x75) {
        L.t.model_id = 527;
    } else {
        L.t.model_id = 531;
    }

    shell = actor_create(KIND_AMMO_CARTRIDGE, 0, &L.pos, actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)&actor->right, &L.t, 0, 0);
    actor_change_model(shell, model);
    actor_spin_x(shell, (int)(angle * 2048.0f / 360.0f));
    shell->flags |= 0x2000000;
    pos = &shell->pos;
    pos->x = L.pos.x;
    pos->y = L.pos.y;
    pos->z = L.pos.z;
}
