/* shadow_camera_create 0x1533b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Creates the camera and frame used to render shadow textures, gives the camera the first render target as its
 * raster (+0x60) and no z-buffer (+0x64), and selects projection 2 (parallel; inferred) (verified from the words).
 * The original also copies four bytes of the silhouette clear colour to a local it never uses. */
#include "shadow.h"
#include "light.h"

typedef struct ClearColourBytes { unsigned char b[4]; } ClearColourBytes;   /* the first four bytes of shadow_clear_colour */

void shadow_camera_create(void)
{
    ClearColourBytes colour;

    shadow_state.camera = RwCameraCreate();
    rw_object_set_frame(shadow_state.camera, RwFrameCreate());
    colour = *(ClearColourBytes *)shadow_clear_colour;
    shadow_state.camera->raster = shadow_state.target_a;
    *(int *)((char *)shadow_state.camera + 0x64) = 0;   /* RwCamera.unknown_64: no z-buffer */
    RwCameraSetProjection(shadow_state.camera, 2);
}
