/* camera_follow_probe 0x110ee0: how close the follow camera's eye may come to its look point: line tests from the look point to the eye moved by each of the view window's four corners (widened 0.25, turned by the game camera's matrix) and by nothing, then three more at the look point's height. *out is the point on the look-to-eye line, the nearest hit's distance less 0.35 from the look point (no less than 0.35 unless `no_minimum`). Returns bits 0-4 for the first five tests that hit. */
#include "camera_actor.h"
#include "camera.h"
#include "collision.h"

typedef struct ViewWindowSize { float x, y; } ViewWindowSize;

int camera_follow_probe(RwV3d *look, RwV3d *eye, RwV3d *out, RwV3d *no_minimum)
{
    ViewWindowSize *window = (ViewWindowSize *)((char *)game_view + 0x68);   /* RwCamera's view window (verified) */
    RwMatrix *view = (RwMatrix *)&game_camera.view[0][0];
    RwV3d corner[5];
    RwV3d p;
    RwV3d dir;
    float wx = window->x + 0.25f;
    float wy = window->y + 0.25f;
    float nearest = 99999.0f;
    float d, k;
    int bits = 0;
    int i;

    corner[0].x = -wx; corner[0].y = -wy; corner[0].z = 0.0f;
    corner[1].x = -wx; corner[1].y = wy;  corner[1].z = 0.0f;
    corner[2].x = wx;  corner[2].y = -wy; corner[2].z = 0.0f;
    corner[3].x = wx;  corner[3].y = wy;  corner[3].z = 0.0f;
    corner[4].x = 0.0f; corner[4].y = 0.0f; corner[4].z = 0.0f;
    for (i = 0; i < 4; i++)
        vec3_components_mul_matrix_transposed(&corner[i].x, &corner[i].y, &corner[i].z, view);
    for (i = 0; i < 5; i++) {
        p.x = eye->x + corner[i].x;
        p.y = eye->y + corner[i].y;
        p.z = eye->z + corner[i].z;
        if (collision_line_test(look, &p, &p, 0))
            bits = (bits | (1 << i)) & 0xff;
        d = vu0_distance(look, &p);
        if (d < nearest)
            nearest = d;
    }
    /* Three more at the look point's height; each counts only when it hits (verified). */
    p.x = eye->x;
    p.y = look->y;
    p.z = eye->z;
    if (collision_line_test(look, &p, &p, 0)) {
        d = vu0_distance(look, &p);
        if (d < nearest)
            nearest = d;
    }
    p.x = p.x + corner[0].x;
    p.z = p.z + corner[0].z;
    if (collision_line_test(look, &p, &p, 0)) {
        d = vu0_distance(look, &p);
        if (d < nearest)
            nearest = d;
    }
    p.x = eye->x + corner[2].x;
    p.y = look->y;
    p.z = eye->z + corner[2].z;
    if (collision_line_test(look, &p, &p, 0)) {
        d = vu0_distance(look, &p);
        if (d < nearest)
            nearest = d;
    }
    dir.x = eye->x - look->x;
    dir.y = eye->y - look->y;
    dir.z = eye->z - look->z;
    camera_vu0_normalize(&dir);
    k = 0.35f;
    if (no_minimum)
        k = 0.0f;
    if (nearest - 0.35f > k)
        k = nearest - 0.35f;
    out->x = look->x + k * dir.x;
    out->y = look->y + k * dir.y;
    out->z = look->z + k * dir.z;
    return bits;
}
