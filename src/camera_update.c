/* camera_update 0x1151e0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the copy tails,
 * state dispatch and normalisation store order reproduce the original's blocks).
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

void camera_update(CameraActor *camera)
{
    RwV3d d, q, r, f;
    SplineWalker walker;
    register CameraWords *w asm("$16") = &camera->words;  /* nudge: the original keeps the words base in $16 */
    RwV3d *fwd, *p;
    register RwV3d *pf asm("$4");  /* nudge: the copy arms build the call's a0 before the loads */
    SplineWalker *wp;
    Actor *actor;
    float dist1, dist2, len, inv, nx, nz;
    register float inv2 asm("$f20");  /* nudge: the second reciprocal starts in $f20 */
    register float old_y asm("$f21");  /* nudge: the original keeps this pre-normalised y in $f21 across the call */
    register float dz asm("$f2");  /* nudge: the first normalisation keeps z in $f2 */
    register float rx asm("$f2");  /* nudge: the second normalisation keeps x in $f2 */
    register float rz asm("$f3");  /* nudge: the second normalisation keeps z in $f3 */
    int both = 0, near_actor, state, follow, three;

    asm volatile("" : "=r"(w) : "0"(w));  /* nudge: make the words base opaque so early accesses use it */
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
            asm volatile("" ::: "memory");  /* nudge: keep this arm's tail separate */
            goto track;
        }
        if (w->follow_mode == 1) {
            register float dx asm("$f1");  /* nudge: the original loads the first component into $f1 */

            actor = actor_by_decl_index(w->stick_decl);
            if (actor->attach) {
                fwd = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
                dx = fwd->x;
            } else {
                fwd = &actor->forward;
                dx = fwd->x;
            }
            d.x = dx;
            asm volatile("" ::: "memory");  /* nudge: keep the first component's store ahead of the rest */
            d.y = fwd->y;
            d.z = fwd->z;
            asm volatile("" ::: "memory");  /* nudge: reload the stored components below */
            d.y = 0.0f;
            q.x = -d.x;
            q.y = 0.0f;
            q.z = -d.z;
            camera_forward_vector(&r, &game_camera);
            dist1 = vec3_distance(&d, &r);
            dist2 = vec3_distance(&q, &r);
            if (dist2 < dist1)
                goto use_q;
            pf = &f;
            f.x = d.x;
            f.y = d.y;
            f.z = d.z;
            goto common_store;
        }
        wp = &walker;
        if ((unsigned int)(w->follow_mode - 2) < 2) {
            Spline *spline = camera_spline_table + w->stick_spline;

            p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
            spline_walker_init(wp, spline, p, 0.0f, 0.0f);
            spline_seek(wp, spline_polyline_nearest(wp));
            if (walker.spline->count == 2) {
                d.x = walker.control[2].pos.x - walker.control[1].pos.x;
                d.y = walker.control[2].pos.y - walker.control[1].pos.y;
                d.z = walker.control[2].pos.z - walker.control[1].pos.z;
            } else {
                spline_tangent(&d, &walker.control[0].pos, &walker.control[1].pos, &walker.control[2].pos, &walker.control[3].pos, walker.t);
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
            rx = r.x;
            rz = r.z;
            len = vu0_sqrt(rx * rx + old_y + rz * rz);
            inv2 = 1.0f / len;
            follow = w->follow_mode;
            three = 3;
            nz = inv2 * rz;
            nx = inv2 * rx;
            inv2 = inv2 * old_y;  /* the reciprocal register now holds the y product */
            r.z = nz;
            r.x = nx;
            r.y = inv2;
            asm volatile("" ::: "memory");  /* nudge: the normalised vector's stores come first */
            f.x = nx;
            f.y = inv2;
            f.z = nz;
            if (follow == three) {
                register float dx3 asm("$f2");  /* nudge: this copy's components use $f2,$f0,$f1 */
                register float dy3 asm("$f0");
                register float dz3 asm("$f1");

                dx3 = d.x;
                pf = &f;
                asm("" : "=r"(pf) : "0"(pf), "f"(dx3));  /* nudge: the argument copy follows the x load */
                dy3 = d.y;
                dz3 = d.z;
                f.x = dx3;
                f.y = dy3;
                f.z = dz3;
                camera_set_stick_frame(pf);
                asm volatile("" ::: "memory");  /* nudge: separate follow mode 3 arm */
                dist1 = vec3_distance(&d, &r);
                dist2 = vec3_distance(&q, &r);
                if (dist2 < dist1)
                    stick_frame_side = 1;
                else
                    stick_frame_side = 2;
            } else {
                dist1 = vec3_distance(&d, &r);
                dist2 = vec3_distance(&q, &r);
                if (dist2 < dist1)
                    goto use_q;
                goto use_d;
            }
        }
        goto track;
use_q:
    pf = &f;
    f.x = q.x;
    f.y = q.y;
    f.z = q.z;
common_store:
    camera_set_stick_frame(pf);
    asm volatile("" ::: "memory");  /* nudge: keep the two copy tails apart */
    goto track;
use_d:
    {
        register float dx2 asm("$f0");  /* nudge: this copy's components use $f0,$f1,$f2 */
        register float dy2 asm("$f1");
        register float dz2 asm("$f2");

        dx2 = d.x;
        pf = &f;
        asm("" : "=r"(pf) : "0"(pf), "f"(dx2));  /* nudge: the argument copy follows the x load */
        dy2 = d.y;
        dz2 = d.z;
        f.x = dx2;
        f.y = dy2;
        f.z = dz2;
        camera_set_stick_frame(pf);
    }
    asm volatile("" ::: "memory");  /* nudge: keep the two copy tails apart */
    goto track;
    case 2:
        if (!both)
            goto end;
track:
        camera_track(camera);
        goto end;
    case 0:
        near_actor = (w->activate_range != 0.0f
                      && (actor = actor_by_decl_index(w->target_decl)) != 0
                      && actor_distance_xz((Actor *)camera, actor) < w->activate_range);
        if (both || near_actor) {
            if (w->class_id == 72 || w->cinematic != 0 || cinematic_mode_get() != 1)
                camera_activate(camera);
        }
        break;
    }
end:
    if (camera_jitter_frames != 0) {
        camera_jitter(1.0f, 100);
        camera_jitter_frames = camera_jitter_frames - 1;
    }
}
