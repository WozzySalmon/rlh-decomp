/* camera_update 0x1151e0: byte for byte the original's (match_check.py: MATCH, 2026-11-23).
 * One update of a scene camera (kind 11). Tracks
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

OWN(0x40f5dc, CameraActor *scene_camera_current);
OWN(0x40f5e0, CameraActor *scene_camera_release);
OWN(0x40f5ec, int camera_jitter_frames);
OWN(0x40f610, CameraActor *camera_queued_current);
OWN(0x40f614, CameraActor *camera_queued_release);
OWN(0x40f618, int camera_swap_pending);

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void camera_update(CameraActor *camera)
{
    RwV3d d, q, r, f;
    SplineWalker walker;
    CameraWords *w = &camera->words;
    RwV3d *p;
    SplineWalker *wp;
    Actor *actor;
    float dist1, dist2, len, inv;
    float inv2;
    float old_y;
    float dz;
    float rx, dy;
    int both = 0, near_actor, state;

    if (trigger_get(w->flag_a))
        both = trigger_get(w->flag_b) != 0;
    if (scene_camera_current == camera && !both && scene_camera_release != 0 && w->state != 2) {
        scene_camera_current = 0;
        w->state = 0;
    }
    if (camera_swap_pending && camera_swap_target == camera && !player_scope_pending_end && !scope_view_active) {
        w->state = 1;
        scene_camera_current = camera_queued_current;
        scene_camera_release = camera_queued_release;
        camera_queued_current = 0;
        camera_queued_release = 0;
        camera_swap_pending = 0;
    }
    state = w->state;
    switch (state) {
    case 3:
        w->blend = 0.0f;
        camera_activate(camera);
    case 1:
        stick_frame_side = 0;
        if (w->follow_mode == 0) {
            camera_forward_vector(&d, &game_camera);
            camera_set_stick_frame(&d);
        } else if (w->follow_mode == 1) {
            actor = actor_by_decl_index(w->stick_decl);
            if (actor->attach) {
                copy_vec3(&d, (RwV3d *)((char *)path_point_position(actor->attach) + 0x20));
            } else {
                copy_vec3(&d, &actor->forward);
            }
            d.y = 0.0f;
            q.x = -d.x;
            q.y = 0.0f;
            q.z = -d.z;
            camera_forward_vector(&r, &game_camera);
            dist1 = vec3_distance(&d, &r);
            dist2 = vec3_distance(&q, &r);
            if (dist2 < dist1) {
                copy_vec3(&f, &q);
                camera_set_stick_frame(&f);
            } else {
                copy_vec3(&f, &d);
                camera_set_stick_frame(&f);
            }
        } else if ((unsigned int)(w->follow_mode - 2) < 2) {
            Spline *spline = camera_spline_table + w->stick_spline;

            wp = &walker;
            p = controlled_actor->attach
                ? actor_target_position(controlled_actor->attach)
                : &controlled_actor->pos;
            spline_walker_init(wp, spline, p, 0.0f, 0.0f);
            spline_seek(wp, spline_polyline_nearest(wp));
            if (walker.spline->count == 2) {
                d.x = walker.control[2].pos.x - walker.control[1].pos.x;
                d.y = walker.control[2].pos.y - walker.control[1].pos.y;
                d.z = walker.control[2].pos.z - walker.control[1].pos.z;
            } else {
                spline_tangent(&d, &walker.control[0].pos, &walker.control[1].pos,
                               &walker.control[2].pos, &walker.control[3].pos, walker.t);
            }
            d.y = 0.0f;
            old_y = d.y;
            dz = d.z;
            len = vu0_sqrt(d.x * d.x + old_y + dz * dz);
            inv = 1.0f / len;
            q.y = old_y;
            d.z = inv * dz;
            d.x = inv * d.x;
            d.y = inv * d.y;
            q.x = -d.x;
            q.z = -d.z;
            camera_forward_vector(&r, &game_camera);
            r.y = 0.0f;
            len = vu0_sqrt(r.x * r.x + r.y * r.y + r.z * r.z);
            inv2 = 1.0f / len;
            f.x = inv2 * r.x;
            f.y = inv2 * r.y;
            f.z = inv2 * r.z;
            copy_vec3(&r, &f);
            if (w->follow_mode == 3) {
                rx = d.x; /* nudge: cross-block local gives d.x $f2 and follow==2 d.z $f2 */
                f.x = rx;
                f.y = d.y;
                f.z = d.z;
                camera_set_stick_frame(&f);
                dist1 = vec3_distance(&d, &r);
                dist2 = vec3_distance(&q, &r);
                if (dist2 < dist1)
                    stick_frame_side = 1;
                else
                    stick_frame_side = 2;
            } else {
                dist1 = vec3_distance(&d, &r);
                dist2 = vec3_distance(&q, &r);
                if (dist2 < dist1) {
                    copy_vec3(&f, &q);
                    camera_set_stick_frame(&f);
                } else {
                    f.x = d.x; /* nudge: cross-block dy/$f1 and rx/$f2 keep d.x/$f0, d.y/$f1, d.z/$f2 */
                    dy = d.y;
                    rx = d.z;
                    f.y = dy;
                    f.z = rx;
                    camera_set_stick_frame(&f);
                }
            }
        }
        camera_track(camera);
        break;
    case 2:
        if (both)
            camera_track(camera);
        break;
    case 0:
        dy = w->activate_range;
        near_actor = (dy != 0.0f
                      && (actor = actor_by_decl_index(w->target_decl)) != 0
                      && actor_distance_xz((Actor *)camera, actor) < w->activate_range);
        if (both || near_actor) {
            if (w->class_id == 72 || w->cinematic != 0 || cinematic_mode_get() != 1)
                camera_activate(camera);
        }
        break;
    }
    if (camera_jitter_frames != 0) {
        camera_jitter(1.0f, 100);
        camera_jitter_frames = camera_jitter_frames - 1;
    }
}
