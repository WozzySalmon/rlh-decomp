/* special_fx_update 0x1d4348: UNCHECKED (match_check.py: NO MATCH, 328 words differ, ours 355 words, original 374;
 * ours' schedule in the mode-0 vector copies and in the spin block, and the colour fade's byte load order, still
 * differ: the original stores the negated right vector to the pos temporary and reloads its z, ours keeps it in a
 * register, and the original reloads 1.0 where ours keeps it in f21).
 * Per-update of a special-fx actor: with the actor visible and a colour entry, sets the tint fields (+0x2a4 to
 * +0x2b4); mode 0 turns it to the camera's axes, mode 1 puts it at the source actor; fades the colour between the
 * entry's two RGBA values over the duration; spins it by the spin entry (degrees per second over 30) and grows its
 * scale; deletes it once its age passes the duration, and adds 1/30 to the age (verified from the words; roles
 * inferred). The original's frame (verified from the words: its 352-byte frame, the addresses its calls take and
 * the reloads from sp+48): one matrix `a` at sp+0 holds the camera axes in its three rows and the negated
 * temporary in its pos slot, then b at +64, c at +128, axis at +192 and the saved position at +208; ours lays the
 * same objects out the same way but keeps the two vectors in registers, so its frame is 336 (one less saved
 * register). */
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
    RwMatrix a, b, c;
    RwV3d axis;
    RwV3d pos;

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
    case 0:
        camera_forward_vector(&a.right, &game_camera);
        camera_up_vector(&a.up, &game_camera);
        camera_right_vector(&a.at, &game_camera);
        a.pos.x = -a.at.x;
        actor->right.x = a.pos.x;
        a.pos.y = -a.at.y;
        actor->right.y = a.pos.y;
        a.pos.z = -a.at.z;
        actor->right.z = a.pos.z;
        actor->up.x = a.up.x;
        actor->up.y = a.up.y;
        actor->up.z = a.up.z;
        a.pos.x = -a.right.x;
        actor->forward.x = a.pos.x;
        a.pos.y = -a.right.y;
        actor->forward.y = a.pos.y;
        a.pos.z = -a.right.z;
        actor->forward.z = a.pos.z;
        break;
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
        unsigned char *cc = (unsigned char *)colours;

        ACTOR_FIELD(actor, float, 0x2ac) = colours[0];
        colours[0] = colours[0] + colours[1];
        if (((int *)colours)[3]) {
            int r, g, b, a;

            s = 1.0f;
            if (d->age <= d->duration)
                s = d->age / d->duration;
            t = 1.0f - s;
            g = (int)(t * cc[9] + s * cc[13]);
            b = (int)(t * cc[10] + s * cc[14]);
            a = (int)(t * cc[11] + s * cc[15]);
            r = (int)(t * cc[8] + s * cc[12]);
            ACTOR_FIELD(actor, int, 0x2a8) =
                (r & 0xff) + ((g & 0xff) << 8) + ((b & 0xff) << 16) + (a << 24);
        }
    }
    if (spin) {
        if (spin[0] != 0.0f || spin[1] != 0.0f || spin[2] != 0.0f) {
            frame_copy_matrix(&a, &actor->right);
            pos = a.pos;
            a.pos.x = 0.0f;
            a.pos.y = 0.0f;
            a.pos.z = 0.0f;
            RwMatrixUpdate(&a);
            b.at.z = 1.0f;
            b.up.y = 1.0f;
            b.right.x = 1.0f;
            b.up.x = 0.0f;
            b.right.z = 0.0f;
            b.right.y = 0.0f;
            b.at.y = 0.0f;
            b.at.x = 0.0f;
            b.up.z = 0.0f;
            b.pos.z = 0.0f;
            b.pos.y = 0.0f;
            b.pos.x = 0.0f;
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
            actor->right.x = c.right.x;
            actor->right.y = c.right.y;
            actor->right.z = c.right.z;
            actor->up.x = c.up.x;
            actor->up.y = c.up.y;
            actor->up.z = c.up.z;
            actor->forward.x = c.at.x;
            actor->forward.y = c.at.y;
            actor->forward.z = c.at.z;
            actor->pos.x = c.pos.x;
            actor->pos.y = c.pos.y;
            actor->pos.z = c.pos.z;
        }
        if (spin[3] != 0.0f)
            actor->model_scale = actor->model_scale + spin[3] * (1.0f / 30.0f);
    }
    if (d->duration < d->age)
        actor_delete(actor);
    d->age = d->age + 1.0f / 30.0f;
}
