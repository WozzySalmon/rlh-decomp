/* camera_apply 0x1100c8: puts the game camera where the scene camera wants it: eases the eye, look point (or view
 * rows) and field of view from where a blend began (smoothstep over word 21's seconds, in 1/30 steps), or sets
 * them at once; finds the eye's world section. */
#include "camera_scene.h"
#include "camera_blend.h"
#include "sound.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f5e8, int camera_blend_finish);
OWN(0x40f5f0, int camera_blend_flag_a);
OWN(0x40f5f4, int camera_blend_flag_b);

void camera_apply(CameraActor *actor_in, RwV3d *look, RwMatrix *matrix, int lag)
{
    CameraWords *w = &actor_in->words;
    Actor *actor = &actor_in->actor;
    Camera *game = &game_camera;
    RwV3d eye;
    RwV3d dest;
    RwV3d look_point;
    RwMatrix rows;       /* the working copy of *matrix, eased and handed to camera_set_view_rows */
    RwMatrix current;    /* the camera's own rows when no look point was saved */
    RwV3d *pos;

    if (w->state == 2)
        return;
    camera_eye_position(&eye, game);
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    dest.x = pos->x;
    dest.y = pos->y;
    dest.z = pos->z;
    if (look) {
        look_point.x = look->x;
        look_point.y = look->y;
        look_point.z = look->z;
    }
    if (matrix)
        rows = *matrix;
    if (camera_blend_finish) {
        w->word42 = w->blend_used;
        camera_set_section(game, w->word44);
        camera_blend_finish = 0;
    }
    if (w->word42 < w->blend_used) {
        float s;
        float u;

        if (!(0.0f < w->blend_used)) {
            w->word42 = 0.0f;
        } else {
            if (camera_blend_flag_a == 0)
                camera_blend_flag_a = 1;
            if (camera_blend_flag_b == 0)
                camera_blend_flag_b = 1;
            if (w->word42 == 0.0f) {
                RwV3d here;

                camera_blend_start.eye.x = eye.x;
                camera_blend_start.eye.y = eye.y;
                camera_blend_start.eye.z = eye.z;
                camera_position(&here, game);
                camera_blend_start.look.x = here.x;
                camera_blend_start.look.y = here.y;
                camera_blend_start.look.z = here.z;
                camera_rotation(game, &camera_blend_start.rotation);
            }
            w->word42 = w->word42 + 0.033333335f;
            if (w->blend_used < w->word42)
                w->word42 = w->blend_used;
            u = w->word42 / w->blend_used;
            s = (3.0f - (u + u)) * (u * u);
            pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            vec3_lerp(&dest, &camera_blend_start.eye, pos, s);
            if (look) {
                if (camera_blend_start.look.x + camera_blend_start.look.y + camera_blend_start.look.z == 0.0f) {
                    camera_look_at(game, &look_point);
                    look = 0;
                    matrix = &current;
                    camera_rotation(game, matrix);
                } else {
                    vec3_lerp(&look_point, &camera_blend_start.look, look, s);
                }
            }
            if (matrix) {
                vec3_lerp(&rows.right, &camera_blend_start.rotation.right, &matrix->right, s);
                vec3_lerp(&rows.up, &camera_blend_start.rotation.up, &matrix->up, s);
                vec3_lerp(&rows.at, &camera_blend_start.rotation.at, &matrix->at, s);
            }
            {
                float now = camera_fov(game);

                if (now != w->view_window) {
                    now = now + (w->view_window - now) * s;
                    camera_set_view_window(game, 0, now, now, 1.4285715f);
                }
            }
        }
    } else {
        float fov;

        w->blend_used = w->blend;
        fov = w->view_window;
        if (camera_fov(game) != fov)
            camera_set_view_window(game, 0, fov, fov, 1.4285715f);
        if (lag) {
            RwV3d step;
            float len;

            step.x = (dest.x - eye.x) * 0.2f;
            step.y = (dest.y - eye.y) * 0.2f;
            step.z = (dest.z - eye.z) * 0.2f;
            len = vu0_sqrt(step.x * step.x + step.y * step.y + step.z * step.z);
            if (0.4f < len) {
                float k = 0.4f / len;

                step.z = step.z * k;
                step.x = step.x * k;
                step.y = step.y * k;
            }
            dest.x = eye.x + step.x;
            dest.y = eye.y + step.y;
            dest.z = eye.z + step.z;
        }
    }
    if (!(dest.x == eye.x && dest.y == eye.y && dest.z == eye.z)) {
        w->word44 = camera_place_at_point(game, &dest);
        if (w->forced_section != -1) {
            w->word44 = w->forced_section;
            camera_set_section(game, w->forced_section);
        }
    }
    if (look)
        camera_look_at(game, &look_point);
    if (matrix)
        camera_set_view_rows(game, &rows);
}
