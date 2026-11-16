/* hud_end 0x16f498: byte for byte the original's (match_check.py: MATCH, 2026-11-12, with ui_draw.h's
 * current_world declared AT_ABS (the original builds its address; the proposal beside this file), the view's
 * rasters kept in a local base, and the replaced rasters through local temporaries).
 * Ends an overlay pass ui_camera_begin began: destroys the temporary light and world, puts back the camera's
 * rasters, the current world, the game camera, the view window, frame and offset, and starts the view update again (verified
 * from the disassembly). Matches with ui_draw.h's current_world declared AT_ABS (the original builds its address): the proposal
 * next to this file. */
#include "ui_draw.h"
#include "level.h"
#include "light.h"

void hud_end(void)
{
    if (ui_light != 0)
        RpLightDestroy(ui_light);
    ui_light = 0;
    RpWorldRemoveCamera(ui_world, game_view);
    view_end_update();
    if (ui_raster_swapped != 0) {
        char *view = (char *)game_view;
        void *colour = *(void **)*(void ***)(view + 0x60);   /* the colour raster's first word */
        void *depth = *(void **)*(void ***)(view + 0x64);    /* the depth raster's */

        ui_raster_swapped = 0;
        *(void **)(view + 0x60) = colour;
        *(void **)(view + 0x64) = depth;
    }
    if (ui_raster_replaced != 0) {
        char *view = (char *)game_view;
        void *colour = ui_saved_colour_raster;
        void *depth = ui_saved_depth_raster;

        *(void **)(view + 0x60) = colour;
        *(void **)(view + 0x64) = depth;
    }
    current_world = ui_saved_world;
    if (ui_world != 0)
        RpWorldDestroy(ui_world);
    ui_world = 0;
    view_copy(&game_camera, &ui_saved_camera);
    RwCameraSetViewWindow(game_view, &ui_saved_view_window);
    rw_object_set_frame(game_view, ui_saved_frame);
    RwCameraSetViewOffset(game_view, &ui_saved_view_offset);
    camera_update_view_matrix(&game_camera);
    view_begin_update();
}
