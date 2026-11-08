/* hud_end 0x16f498: ends an overlay pass ui_camera_begin began: destroys the temporary light and world, puts back the camera's
 * rasters, the current world, the game camera, the view window, frame and offset, and starts the view update again (verified
 * from the disassembly). */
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
        void *colour = *(void **)GAME_VIEW_FIELD(void *, 0x60);
        void *depth = *(void **)GAME_VIEW_FIELD(void *, 0x64);

        ui_raster_swapped = 0;
        GAME_VIEW_FIELD(void *, 0x60) = colour;
        GAME_VIEW_FIELD(void *, 0x64) = depth;
    }
    if (ui_raster_replaced != 0) {
        GAME_VIEW_FIELD(void *, 0x60) = ui_saved_colour_raster;
        GAME_VIEW_FIELD(void *, 0x64) = ui_saved_depth_raster;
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
