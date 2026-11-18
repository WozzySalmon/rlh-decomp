/* special_fx_update 0x1d4348: UNCHECKED (match_check.py: NO MATCH, 173 words differ, ours 374 words, original 374; the mode-0 pos store and reload order, the colour-fade byte-load schedule, the spin b-matrix zero/flag schedule and the final row-copy interleaving still differ).
 * Per-update of a special-fx actor: with the actor visible and a colour entry, sets the tint fields (+0x2a4 to
 * +0x2b4); mode 0 turns it to the camera's axes, mode 1 puts it at the source actor; fades the colour between the
 * entry's two RGBA values over the duration; spins it by the spin entry (degrees per second over 30) and grows its
 * scale; deletes it once its age passes the duration, and adds 1/30 to the age (verified from the words; roles
 * inferred). The original's frame (verified from the words: its 352-byte frame, the addresses its calls take and
 * the reloads from sp+48): one matrix `a` at sp+0 holds the camera axes in its three rows and the negated
 * temporary in its pos slot, then b at +64, c at +128, axis at +192 and the saved position at +208; this version
 * has that frame, saving s0-s5, ra and f20, and materialises the b-matrix constants after RwMatrixUpdate. */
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
    case 0: {
        RwV3d *r, *u, *f, *p;

        camera_forward_vector(&a.right, &game_camera);
        camera_up_vector(&a.up, &game_camera);
        camera_right_vector(&a.at, &game_camera);
        r = &actor->right;
        u = &actor->up;
        f = &actor->forward;
        p = &a.pos;
        {
            /* nudge: pin ny and nz to the original's f2/f0 */
            float nx = -a.at.x;
            register float ny asm("$f2") = -a.at.y;
            register float nz asm("$f0") = -a.at.z;
            r->y = ny;
            p->x = nx;
            p->z = nz;
            p->y = ny;
            r->x = nx;
            r->z = p->z;
        }
        u->x = a.up.x;
        u->y = a.up.y;
        u->z = a.up.z;
        {
            /* nudge: pin the second vector's z to f0 */
            float nx = -a.right.x;
            float ny = -a.right.y;
            register float nz asm("$f0") = -a.right.z;
            f->x = nx;
            p->x = nx;
            p->z = nz;
            p->y = ny;
            f->y = ny;
            f->z = p->z;
        }
        break;
    }
    case 1: {
        Actor *source = d->source;
        RwV3d *p, *q;

        if (source->attach)
            p = actor_target_position(source->attach);
        else
            p = &source->pos;
        q = &actor->pos;
        q->x = p->x;
        q->y = p->y;
        q->z = p->z;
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
            unsigned char c9, c13, c10, c14, c11, c12, c8, c15;

            s = 1.0f;
            if (d->age <= d->duration)
                s = d->age / d->duration;
            t = 1.0f - s;
            /* nudge: raise the fade s also, so the sub and the byte conversions interleave */
            asm("" : "=f"(s) : "0"(s));
            /* nudge: raise the priority of the fade t subtraction */
            asm("" : "=f"(t) : "0"(t));
            c15 = cc[15];
            c11 = cc[11];
            c13 = cc[13];
            c8 = cc[8];
            c10 = cc[10];
            c12 = cc[12];
            c14 = cc[14];
            c9 = cc[9];
            a = (int)(t * (float)c11 + s * (float)c15);
            r = (int)(t * (float)c8 + s * (float)c12);
            g = (int)(t * (float)c9 + s * (float)c13);
            b = (int)(t * (float)c10 + s * (float)c14);
            ACTOR_FIELD(actor, int, 0x2a8) =
                (r & 0xff) + (a << 24) + ((b & 0xff) << 16) + ((g & 0xff) << 8);
        }
    }
    if (spin) {
        if (spin[0] != 0.0f || spin[1] != 0.0f || spin[2] != 0.0f) {
            RwV3d *r, *u, *f, *p;
            float zero;

            r = &actor->right;
            frame_copy_matrix(&a, r);
            pos = a.pos;
            /* nudge: integer zero stores are the original's a.pos zeroing */
            *(int *)&a.pos.x = 0;
            *(int *)&a.pos.y = 0;
            *(int *)&a.pos.z = 0;
            RwMatrixUpdate(&a);
            {
                /* nudge: f2/f0 are the constant registers in this block */
                register float one asm("$f2") = 1.0f;
                register float zinit asm("$f0") = 0.0f;

                /* nudge: materialise the constants here, not across the calls */
                asm("" : "=f"(one) : "0"(one));
                asm("" : "=f"(zinit) : "0"(zinit));
                b.at.z = one;
                b.up.y = one;
                b.right.x = one;
                b.pos.y = zinit;
                b.pos.x = zinit;
                b.up.x = zinit;
                b.right.z = zinit;
                b.right.y = zinit;
                b.at.y = zinit;
                b.at.x = zinit;
                b.up.z = zinit;
                b.pos.z = zinit;
                b.flags |= 0x20003;
            }
            zero = 0.0f;
            if (spin[0] != zero) {
                axis.x = 1.0f; axis.y = 0.0f; axis.z = 0.0f;
                RwMatrixRotate(&b, &axis, spin[0] * (1.0f / 30.0f), 2);
            }
            if (spin[1] != zero) {
                axis.x = 0.0f; axis.y = 1.0f; axis.z = 0.0f;
                RwMatrixRotate(&b, &axis, spin[1] * (1.0f / 30.0f), 2);
            }
            if (spin[2] != zero) {
                axis.x = 0.0f; axis.y = 0.0f; axis.z = 1.0f;
                RwMatrixRotate(&b, &axis, spin[2] * (1.0f / 30.0f), 2);
            }
            RwMatrixMultiply(&c, &a, &b);
            c.pos = pos;
            RwMatrixUpdate(&c);
            /* the original copies actor->right in this register-free shape */
            {
                float rx;
                float ry;
                float rz;
                rx = c.right.x;
                ry = c.right.y;
                rz = c.right.z;
                r->x = rx;
                r->y = ry;
                r->z = rz;
            }
            u = &actor->up;
            /* nudge: the original's up.y copy uses f1 */
            {
                float ux;
                register float uy asm("$f1");
                float uz;
                ux = c.up.x;
                uy = c.up.y;
                uz = c.up.z;
                u->x = ux;
                u->y = uy;
                u->z = uz;
            }
            f = &actor->forward;
            /* nudge: the original's forward x/y copies use f1/f2 */
            {
                register float fx asm("$f1");
                register float fy asm("$f2");
                float fz;
                fx = c.at.x;
                fy = c.at.y;
                fz = c.at.z;
                f->x = fx;
                f->z = fz;
                f->y = fy;
            }
            p = &actor->pos;
            /* nudge: the original's pos.y copy uses f2 */
            {
                float px;
                register float py asm("$f2");
                float pz;
                px = c.pos.x;
                py = c.pos.y;
                pz = c.pos.z;
                p->y = py;
                p->x = px;
                p->z = pz;
            }
        }
        if (spin[3] != 0.0f)
            actor->model_scale = actor->model_scale + spin[3] * (1.0f / 30.0f);
    }
    if (d->age > d->duration)
        actor_delete(actor);
    d->age = d->age + 1.0f / 30.0f;
}
