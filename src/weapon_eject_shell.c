/* weapon_eject_shell 0x147d60: a shot throws a spent shell casing. At the
 * weapon's ejection frame (model frame 9 when mode_flags is negative, then
 * frame 3) it makes a kind 0x1b actor with a random velocity (mostly along
 * the weapon's negated right axis), a random spin and the floor height 10
 * below, in the model 0x75 / 0x76 / 0x77 the weapon calls for, tilted about
 * X. The template record handed to actor_create is only written in part,
 * as in the original (the rest is whatever the stack held; the checker
 * clears it). */
#include "weapon.h"
#include "collision.h"
#include "rand.h"

void *memset(void *s, int c, unsigned int n);
RwV3d *path_point_position(void *attach);   /* 0x192970 */
Actor *actor_create(int kind, int a1, RwV3d *pos, void *matrix, void *data, int a5, int a6);   /* 0x18b988 */
void actor_change_model(Actor *actor, int model);   /* 0x190f78 */
void actor_spin_x(Actor *actor, int angle);         /* 0x107440 */

#define TICK 0.03333333507180214f   /* 1/30 */

/* The local frame of the original, in one record because actor_create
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

void weapon_eject_shell(Weapon *weapon)
{
    Actor *actor = &weapon->actor;
    ShellFrame L;
    void *frame;
    Actor *shell;
    RwV3d *v;
    float angle;
    int model;
    unsigned int flags;
    float inherited;

    /* f23 is not set on every path below; the original uses the caller's. */
    __asm__ volatile("mov.s %0, $f23" : "=f"(inherited));
    angle = inherited;

    flags = weapon->mode_flags;
    frame = 0;
    if ((int)flags < 0)
        frame = anim_find_frame_by_id(actor->anim, 9);
    if (!frame) {
        frame = anim_find_frame_by_id(actor->anim, 3);
        if (!frame)
            return;
    }
    frame_world_position(frame, &L.pos);

    if (actor->attach)
        v = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        v = &actor->forward;
    L.forward.x = v->x;
    L.forward.y = v->y;
    L.forward.z = v->z;
    if (actor->attach)
        v = path_point_position(actor->attach);
    else
        v = &actor->right;
    L.neg_right.x = -v->x;
    L.neg_right.y = -v->y;
    L.neg_right.z = -v->z;

    memset(&L.t, 0, 52);
    L.t.velocity_x = (L.neg_right.x + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;
    L.t.velocity_y = (L.neg_right.y + rand_float_range(1.5f, 2.5f)) * TICK;
    L.t.velocity_z = (L.neg_right.z + rand_float_range(-0.5f, 0.5f)) * 0.5f * TICK;
    L.t.word8 = 0;
    L.t.spin = rand_float_range(-15.0f, 15.0f);
    L.probe = L.pos;
    L.t.floor_height = collision_floor_height_below(&L.probe, 0, 10.0f);
    L.t.word1 = -1;
    L.t.word11 = -1;

    if ((int)flags >= 0) {
        if (flags & 0x20) {
            if (weapon->shell_kind == 0x71) {
                model = 0x77;
                angle = 0.0f;
            } else {
                angle = 90.0f;
                model = 0x75;
            }
        } else if (weapon->kind == 0x124) {
            model = 0x76;
            angle = 0.0f;
        } else {
            angle = 90.0f;
            model = 0x75;
        }
    } else if (flags & 0x40) {
        model = (weapon->shell_kind_alt == 0x71) ? 0x77 : 0x75;
    } else {
        model = (weapon->kind == 0x124) ? 0x76 : 0x75;
    }
    L.t.model_id = (model == 0x75) ? 527 : 531;

    shell = actor_create(0x1b, 0, &L.pos, actor->attach ? (void *)path_point_position(actor->attach) : (void *)&actor->right, &L.t, 0, 0);
    actor_change_model(shell, model);
    actor_spin_x(shell, (int)(angle * 2048.0f / 360.0f));
    shell->flags |= 0x2000000;
    shell->pos.x = L.pos.x;
    shell->pos.y = L.pos.y;
    shell->pos.z = L.pos.z;
}
