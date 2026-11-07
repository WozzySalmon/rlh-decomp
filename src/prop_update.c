/* prop_update 0x12cda8: one update of a prop: its on/off clip states, a swap
 * of model, travel along a camera spline, a turn in progress, and its beam. */
#include "gameplay.h"
#include "camera_actor.h"
#include "camera_track.h"

void anim_clip_start(AnimState *anim, const char *name);   /* 0x19ced0 */
void prop_beam_update(Actor *actor);                       /* 0x12c6a8 */

void prop_update(Actor *actor)
{
    PropData *p = (PropData *)((char *)actor + 0x168);
    int state;

    if (p->clear_body_flag == 0 && ACTOR_BODY(actor)) {
        int *body = (int *)ACTOR_BODY(actor);
        if (body[4] != 0)
            body[4] = 0;
    }
    if (trigger_get(p->active_trigger)) {
        state = ACTOR_STATE(actor);
        if (state - 1 >= 2U && state != 4) {
            if (p->alt_clip) {
                int clip = p->clip_b;
                actor_start_clip(actor, clip ? clip : 1, 0x11);
                ACTOR_STATE(actor) = 2;
            } else {
                int clip = p->clip_a;
                actor_start_clip(actor, clip ? clip : 0x68, 0x12);
                ACTOR_STATE(actor) = 1;
            }
        }
    } else {
        state = ACTOR_STATE(actor);
        if (state == 1) {
            int clip = p->clip_a;
            actor_start_clip(actor, clip ? clip : 0x68, 0x16);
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
        RwV3d pos, dir, newpos, step, tangent;
        RwMatrix m;
        float speed;

        pos = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        if (actor->attach) {
            float *row = (float *)path_point_position(actor->attach);
            dir.x = row[8]; dir.y = row[9]; dir.z = row[10];
        } else {
            dir = actor->forward;
        }
        speed = p->spline_speed * 0.033333335f;
        step.x = speed * dir.x;
        step.z = speed * dir.z;
        step.y = speed * dir.y;
        newpos.x = pos.x + step.x;
        newpos.y = pos.y + step.y;
        newpos.z = pos.z + step.z;
        p->spline_pos = path_spline_nearest(&pos, &newpos, p->spline, &dir, 0.0f, p->spline_pos);
        tangent = dir;
        camera_vu0_normalize(&tangent);
        dir = tangent;
        matrix_from_direction(&m, &dir);
        actor->right = m.right;
        actor->flags |= ACTOR_MOVED;
        actor->body_pos = m.up;
        actor->forward = m.at;
        actor->pos = pos;
    }
    if (p->turning) {
        float rate = p->turn_rate * 0.033333335f;
        float diff = p->turn_angle - p->turn_target;
        RwMatrix m;
        RwV3d dir;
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
        actor->right = m.right;
        actor->body_pos = m.up;
        actor->forward = m.at;
    }
    if (p->has_sound)
        prop_beam_update(actor);
}
