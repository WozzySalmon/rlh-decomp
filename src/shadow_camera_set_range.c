/* shadow_camera_set_range 0x1534b0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the shadow camera's far plane to twice `range`, its near plane to range * 0.001 (0x3a83126f) and its view
 * window to range by range. */
#include "shadow.h"

void shadow_camera_set_range(float range)
{
    RwV2d window;

    RwCameraSetFarClipPlane(shadow_state.camera, range + range);
    RwCameraSetNearClipPlane(shadow_state.camera, range * 0.001f);
    window.x = range;
    window.y = range;
    RwCameraSetViewWindow(shadow_state.camera, &window);
}
