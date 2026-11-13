/* camera_sphere_visible 0x1a01b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Whether a sphere is inside the game view's frustum.
 * The centre and radius go in a RenderWare sphere; when `unknown` is set the radius is scaled by 0.82 first
 * (verified: the constant 0x3f51eb85 and the test that skips it). The result is 1 when
 * RwCameraFrustumTestSphere says the sphere is visible, else 0 (verified: sltu of its result).
 * `camera` is never read (verified); the view it tests against is game_view. */
#include "camera.h"
#include "renderware.h"

OWN(0x410244, void *game_view);

int camera_sphere_visible(Camera *camera, RwV3d *center, int unknown, float radius)
{
    RwSphere sphere;

    sphere.center.x = center->x;
    sphere.center.y = center->y;
    sphere.center.z = center->z;
    if (unknown)
        radius = radius * 0.82f;
    sphere.radius = radius;
    return RwCameraFrustumTestSphere(game_view, &sphere) != 0;
}
