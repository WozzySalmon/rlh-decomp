/* prop_update 0x12cda8: one update of a prop: its on/off clip states, a swap
 * of model, travel along a camera spline, a turn in progress, and its beam. */
#include "gameplay.h"
#include "camera_actor.h"
#include "camera_track.h"
#include "anim.h"

/* The unit vector of *v on VU0, worked on in place in its own memory (lqc2 and
 * sqc2 off the vector's address, no copy), as prop_update's words have it. */
static __inline__ void prop_vu0_normalize(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v) : "memory");
}

void prop_update(Actor *actor)
{
    PropData *p = (PropData *)(ACTOR_DATA(actor));
    int state;

    if (p->clear_body_flag == 0 && ACTOR_BODY(actor)) {
        int *body = (int *)ACTOR_BODY(actor);
        if (body[4] != 0)
            body[4] = 0;
    }
    if (trigger_get(p->active_trigger)) {
        state = ACTOR_STATE(actor);
        if (state - 1 >= 2U && state != 4) {
            if (p->alt_clip == 0) {
                int clip = p->clip_a;
                if (clip == 0)
                    actor_start_clip(actor, 0x68, 0x12);
                else
                    actor_start_clip(actor, clip, 0x12);
                ACTOR_STATE(actor) = 1;
            } else {
                int clip = p->clip_b;
                if (clip == 0)
                    actor_start_clip(actor, 1, 0x11);
                else
                    actor_start_clip(actor, clip, 0x11);
                ACTOR_STATE(actor) = 2;
            }
        }
    } else {
        state = ACTOR_STATE(actor);
        if (state == 1) {
            int clip = p->clip_a;
            if (clip == 0)
                actor_start_clip(actor, 0x68, 0x16);
            else
                actor_start_clip(actor, clip, 0x16);
            ACTOR_STATE(actor) = 3;
        } else if (state == 2) {
            anim_clip_start(actor->anim, 0);
            ACTOR_STATE(actor) = 0;
        } else if (state == 4) {
            if (actor_clip_done(actor))
                ACTOR_STATE(actor) = 0;
        } else if (p->swap_model != 0) {
            if (trigger_get(p->swap_trigger) && p->model_now != p->swap_model)
                actor_change_model(actor, p->swap_model);
        }
    }
    if (p->spline != 0 && trigger_get(p->active_trigger)) {
      {
        RwV3d pos, dir, newpos, step;
        RwMatrix m;
        float speed;
        RwV3d *from;
        RwV3d *d;
        RwV3d *t;
        RwV3d *r;
        RwV3d *u;
        RwV3d *f;
        RwV3d *q;

        from = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        pos.x = from->x;
        pos.y = from->y;
        pos.z = from->z;
        if (actor->attach) {
            d = (RwV3d *)&((RwMatrix *)path_point_position(actor->attach))->at;
            dir.x = d->x;
            dir.y = d->y;
            dir.z = d->z;
        } else {
            d = &actor->forward;
            dir.x = d->x;
            dir.y = d->y;
            dir.z = d->z;
        }
        speed = p->spline_speed * 0.033333335f;
        step.x = speed * dir.x;
        step.y = speed * dir.y;
        step.z = speed * dir.z;
        newpos.x = pos.x + step.x;
        newpos.y = pos.y + step.y;
        newpos.z = pos.z + step.z;
        p->spline_pos = path_spline_nearest(&pos, &newpos, p->spline, &dir, 0.0f, p->spline_pos);
        t = &step;
        t->x = dir.x;
        t->y = dir.y;
        t->z = dir.z;
        prop_vu0_normalize(&step);
        dir.x = t->x;
        dir.y = t->y;
        dir.z = t->z;
        matrix_from_direction(&m, &dir);
        r = &actor->right;
        u = &actor->up;
        f = &actor->forward;
        q = &actor->pos;
        r->x = m.right.x;
        r->y = m.right.y;
        r->z = m.right.z;
        actor->flags |= ACTOR_MOVED;
        u->x = m.up.x;
        u->y = m.up.y;
        u->z = m.up.z;
        f->x = m.at.x;
        f->y = m.at.y;
        f->z = m.at.z;
        q->x = pos.x;
        q->y = pos.y;
        q->z = pos.z;
      }
    }
    if (p->turning) {
        float diff = p->turn_angle - p->turn_target;
        float rate = p->turn_rate * 0.033333335f;
        RwV3d dir;
        RwMatrix m;
        RwV3d *r;
        RwV3d *u;
        RwV3d *f;
        int idx;

        if (__builtin_fabsf(diff) < __builtin_fabsf(rate)) {
            p->turn_angle = p->turn_target;
            p->turning = 0;
        } else {
            p->turn_angle = p->turn_angle + rate;
        }
        idx = (int)(p->turn_angle * 2048.0f / 360.0f) & TURN_MASK;
        dir.y = 0.0f;
        dir.x = sin_table[idx];
        dir.z = cos_table[idx];
        matrix_from_direction(&m, &dir);
        r = &actor->right;
        u = &actor->up;
        f = &actor->forward;
        r->x = m.right.x;
        r->y = m.right.y;
        r->z = m.right.z;
        u->x = m.up.x;
        u->y = m.up.y;
        u->z = m.up.z;
        f->x = m.at.x;
        f->y = m.at.y;
        f->z = m.at.z;
    }
    if (p->has_sound)
        prop_beam_update(actor);
}
