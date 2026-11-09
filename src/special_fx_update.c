/* special_fx_update 0x1d4348: UNCHECKED (match_check.py: NO MATCH, 361 words differ, ours 358 words, original 374; a first translation: the shape is the original's but the frame (352 vs 384) and the float registers differ from the first words on). Per-update of a special-fx actor: with the actor visible and a colour entry, sets the tint fields (+0x2a4 to +0x2b4); mode 0 turns it to the camera's axes, mode 1 puts it at the source actor; fades the colour between the entry's two RGBA values over the duration; spins it by the spin entry (degrees per second over 30) and grows its scale; deletes it once its age passes the duration, and adds 1/30 to the age (verified from the words; roles inferred). */
#include "special_fx.h"
#include "camera.h"
#include "joint_pose.h"
#include "player.h"
#include "renderware.h"

void special_fx_update(Actor *actor)
{
    SpecialFxData *d = SPECIAL_FX(actor);
    float *colours = 0;
    float *spin = 0;
    SpecialFxEntry *entry_a = d->slot[6];
    SpecialFxEntry *entry_b = d->slot[7];

    if (entry_a)
        colours = (float *)((char *)entry_a + 8);
    if (entry_b)
        spin = (float *)((char *)entry_b + 8);
    if ((actor->flags & 2) && colours) {
        ACTOR_FIELD(actor, int, 0x2a4) = 1;
        ACTOR_FIELD(actor, float, 0x2b4) = 1.0f;
        ACTOR_FIELD(actor, int, 0x2a8) = ((int *)colours)[2];
        ACTOR_FIELD(actor, float, 0x2ac) = colours[0];
    }
    switch (d->mode) {
    case 0: {
        RwV3d forward, up, right, t;

        camera_forward_vector(&forward, &game_camera);
        camera_up_vector(&up, &game_camera);
        camera_right_vector(&right, &game_camera);
        t.x = -right.x;
        t.y = -right.y;
        t.z = -right.z;
        actor->right.x = t.x;
        actor->right.y = t.y;
        actor->right.z = t.z;
        actor->up.x = up.x;
        actor->up.y = up.y;
        actor->up.z = up.z;
        t.x = -forward.x;
        t.y = -forward.y;
        t.z = -forward.z;
        actor->forward.x = t.x;
        actor->forward.y = t.y;
        actor->forward.z = t.z;
        break;
    }
    case 1: {
        Actor *source = d->source;
        RwV3d *p;

        if (source->attach)
            p = actor_target_position(source->attach);
        else
            p = &source->pos;
        actor->pos.x = p->x;
        actor->pos.y = p->y;
        actor->pos.z = p->z;
        break;
    }
    }
    if (colours) {
        float t, s;
        unsigned char *c = (unsigned char *)colours;

        ACTOR_FIELD(actor, float, 0x2ac) = colours[0];
        colours[0] = colours[0] + colours[1];
        if (((int *)colours)[3]) {
            s = 1.0f;
            if (d->age <= d->duration)
                s = d->age / d->duration;
            t = 1.0f - s;
            ACTOR_FIELD(actor, int, 0x2a8) =
                ((int)(t * c[8] + s * c[12]) & 0xff) +
                (((int)(t * c[9] + s * c[13]) & 0xff) << 8) +
                (((int)(t * c[10] + s * c[14]) & 0xff) << 16) +
                ((int)(t * c[11] + s * c[15]) << 24);
        }
    }
    if (spin) {
        if (spin[0] != 0.0f || spin[1] != 0.0f || spin[2] != 0.0f) {
            RwMatrix a, b, c;
            RwV3d axis;
            RwV3d pos;

            frame_copy_matrix(&a, &actor->right);
            pos = a.pos;
            a.pos.x = 0.0f;
            a.pos.y = 0.0f;
            a.pos.z = 0.0f;
            RwMatrixUpdate(&a);
            b.right.x = 1.0f; b.right.y = 0.0f; b.right.z = 0.0f;
            b.up.x = 0.0f; b.up.y = 1.0f; b.up.z = 0.0f;
            b.at.x = 0.0f; b.at.y = 0.0f; b.at.z = 1.0f;
            b.pos.x = 0.0f; b.pos.y = 0.0f; b.pos.z = 0.0f;
            b.flags |= 0x20003;
            if (spin[0] != 0.0f) {
                axis.x = 1.0f; axis.y = 0.0f; axis.z = 0.0f;
                RwMatrixRotate(&b, &axis, spin[0] * (1.0f / 30.0f), 2);
            }
            if (spin[1] != 0.0f) {
                axis.x = 0.0f; axis.y = 1.0f; axis.z = 0.0f;
                RwMatrixRotate(&b, &axis, spin[1] * (1.0f / 30.0f), 2);
            }
            if (spin[2] != 0.0f) {
                axis.x = 0.0f; axis.y = 0.0f; axis.z = 1.0f;
                RwMatrixRotate(&b, &axis, spin[2] * (1.0f / 30.0f), 2);
            }
            RwMatrixMultiply(&c, &a, &b);
            c.pos = pos;
            RwMatrixUpdate(&c);
            actor->right = c.right;
            actor->up = c.up;
            actor->forward = c.at;
            actor->pos = c.pos;
        }
        if (spin[3] != 0.0f)
            actor->model_scale = actor->model_scale + spin[3] * (1.0f / 30.0f);
    }
    if (d->duration < d->age)
        actor_delete(actor);
    d->age = d->age + 1.0f / 30.0f;
}
