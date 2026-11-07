/* camera_update 0x1151e0: one update of a scene camera (kind 11). Tracks
 * whether both its activation flags are set, hands the current-camera slot
 * back when they drop, performs a queued camera swap, then by state: 0 idle
 * (activates when the flags are set or the declared actor is near, unless
 * a cinematic is running), 1 active and 3 forced (set the chase stick frame
 * from the follow mode, then camera_track), 2 disabled (tracks while the
 * flags hold). Last, the view jitter countdown. */
#include "camera_actor.h"
#include "camera.h"
#include "chase.h"
#include "gameplay.h"
#include "path.h"
#include "player.h"
#include "screenfx.h"
#include "spline.h"
#include "weapon.h"

int trigger_get(int n);

void camera_update(CameraActor *camera)
{
    CameraWords *w = &camera->words;
    RwV3d d, q, r, f, a;
    RwV3d *fwd, *p;
    SplineWalker walker;
    Actor *actor;
    float dist1, dist2, len, inv;
    int both = 0, near_actor = 0, state;

    if (trigger_get(w->flag_a))
        both = trigger_get(w->flag_b) != 0;
    if (scene_camera_current == camera && !both && scene_camera_release != 0 && w->state != 2) {
        scene_camera_current = 0;
        w->state = 0;
    }
    if (camera_swap_pending && camera_swap_target == camera && !player_scope_pending_end && !weapon_beam_suspended) {
        w->state = 1;
        scene_camera_current = camera_queued_current;
        scene_camera_release = camera_queued_release;
        camera_queued_current = 0;
        camera_queued_release = 0;
        camera_swap_pending = 0;
    }
    state = w->state;
    if (state == 0) {
        if (w->activate_range != 0.0f && (actor = actor_by_decl_index(w->target_decl)) != 0
            && actor_distance_xz((Actor *)camera, actor) < w->activate_range)
            near_actor = 1;
        if (both || near_actor) {
            if (w->class_id == 72 || w->cinematic != 0 || cinematic_mode_get() != 1)
                camera_activate(camera);
        }
    } else if (state == 2) {
        if (!both)
            goto end;
        camera_track(camera);
    } else if (state == 1 || state == 3) {
        if (state == 3) {
            w->blend = 0.0f;
            camera_activate(camera);
        }
        stick_frame_side = 0;
        if (w->follow_mode == 0) {
            camera_forward_vector(&d, &game_camera);
            camera_set_stick_frame(&d);
        } else if (w->follow_mode == 1) {
            actor = actor_by_decl_index(w->stick_decl);
            fwd = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
            d.x = fwd->x;
            d.y = 0.0f;
            d.z = fwd->z;
            q.x = -d.x;
            q.y = 0.0f;
            q.z = -d.z;
            camera_forward_vector(&r, &game_camera);
            dist1 = vec3_distance(&d, &r);
            dist2 = vec3_distance(&q, &r);
            if (dist2 < dist1)
                camera_set_stick_frame(&q);
            else
                camera_set_stick_frame(&d);
        } else if ((unsigned int)(w->follow_mode - 2) < 2) {
            Spline *spline = camera_spline_table + w->stick_spline;

            p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
            spline_walker_init(&walker, spline, p, 0.0f, 0.0f);
            spline_seek(&walker, spline_polyline_nearest(&walker));
            if (walker.spline->count == 2) {
                d.x = walker.control[2].pos.x - walker.control[1].pos.x;
                d.y = walker.control[2].pos.y - walker.control[1].pos.y;
                d.z = walker.control[2].pos.z - walker.control[1].pos.z;
            } else {
                spline_tangent(&d, &walker.control[0].pos, &walker.control[1].pos, &walker.control[2].pos, &walker.control[3].pos, walker.t);
            }
            d.y = 0.0f;
            len = vu0_sqrt(d.x * d.x + d.y + d.z * d.z);
            inv = 1.0f / len;
            d.z = inv * d.z;
            d.x = inv * d.x;
            d.y = inv * d.y;
            q.x = -d.x;
            q.y = d.y;
            q.z = -d.z;
            camera_forward_vector(&r, &game_camera);
            len = vu0_sqrt(r.x * r.x + 0.0f + r.z * r.z);
            inv = 1.0f / len;
            r.z = inv * r.z;
            r.x = inv * r.x;
            r.y = inv * 0.0f;
            if (w->follow_mode == 3) {
                f = d;
                camera_set_stick_frame(&f);
                dist1 = vec3_distance(&d, &r);
                dist2 = vec3_distance(&q, &r);
                stick_frame_side = (dist2 < dist1) ? 1 : 2;
            } else {
                dist1 = vec3_distance(&d, &r);
                dist2 = vec3_distance(&q, &r);
                if (dist2 < dist1)
                    f = q;
                else
                    f = d;
                camera_set_stick_frame(&f);
            }
        }
        camera_track(camera);
    }
end:
    if (camera_jitter_frames != 0) {
        camera_jitter(1.0f, 100);
        camera_jitter_frames = camera_jitter_frames - 1;
    }
}
