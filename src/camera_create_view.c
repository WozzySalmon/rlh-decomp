/* camera_create_view 0x19ff88: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Makes the RenderWare camera the game draws with (verified: disassembly): in memory layer 4, a camera, its frame and
 * a 512 by 448 colour raster (type 2) and depth raster (type 1) (type numbers: inferred); on any failure it returns
 * leaving `game_view` as it was made. Then the file's near and far planes, a 60 degree window (aspect 1.4286 =
 * 0x3fb6db6e) through camera_set_view_window, and marks the camera (debug_draw_enabled = 1, placed = 0). */
#include "camera.h"
#include "mem.h"
#include "renderware.h"
#include "light.h"

OWN(0x410244, void *game_view);

#define VIEW ((RwCamera *)game_view)
/* RwCamera.unknown_64: the depth raster (inferred: set to the type-1 raster). Written as an int, and kept in an int
 * local: a pointer-typed store would make the compiler reload game_view after it, which the original does not. */
#define VIEW_DEPTH_RASTER(v) (*(int *)((char *)(v) + 0x64))

void camera_create_view(Camera *camera)
{
    int depth;
    int window[4];   /* x, y, width, height: filled and never read (verified) */

    mem_layer_push(4, 0);
    game_view = RwCameraCreate();
    camera->placed = 0;
    if (!game_view)
        return;
    window[0] = 0;
    window[1] = 0;
    window[2] = 512;
    window[3] = 448;
    rw_object_set_frame(game_view, RwFrameCreate());
    VIEW->raster = RwRasterCreate(512, 448, 0, 2);
    depth = (int)RwRasterCreate(512, 448, 0, 1);
    VIEW_DEPTH_RASTER(game_view) = depth;
    if (!VIEW->frame)
        return;
    if (!VIEW->raster)
        return;
    if (!depth)
        return;
    RwCameraSetFarClipPlane(game_view, game_far_plane);
    RwCameraSetNearClipPlane(game_view, game_near_plane);
    camera_set_view_window(camera, 0, 60.0f, 60.0f, 1.4285715f);
    camera->debug_draw_enabled = 1;
    mem_layer_pop(4);
}
