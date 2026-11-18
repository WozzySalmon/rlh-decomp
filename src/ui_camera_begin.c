/* ui_camera_begin 0x16f180: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the camera's rasters
 * and the current world read through one local base each (game_view, and render_camera's first word +4), its six
 * world-bounds stores in reverse memory order, and the view offset cleared in the chained form (mtc1+swc1)).
 * Begins an overlay pass (the HUD, the menus): optionally swaps the camera's rasters for the caller's
 * (a1, a2) or for sub-rasters of its own (a0 is the sub-rectangle), clears the depth buffer (a3), saves the camera's view window,
 * frame and offset and the game camera, resets it to a 60 degree view (wide when a4), makes a temporary world with the camera in it
 * and a directional light (verified from the disassembly; hud_end undoes it). Both saved rasters are the camera's +0x60 one: the
 * original stores the same word twice, so hud_end puts back that one for both (verified). */
#include "ui_draw.h"
#include "level.h"
#include "light.h"
#include "model_instance.h"

void ui_camera_begin(int sub_rect, int colour_raster, int depth_raster, int clear_depth, int wide)
{
    unsigned char black[4];
    char *engine;
    RwV2d offset;
    RwBBoxBounds bounds;
    RwRGBAReal colour;

    view_end_update();
    if (colour_raster != 0 && depth_raster != 0) {
        char *view = (char *)game_view;    /* the camera's rasters through one base: the original loads game_view once */
        ui_saved_colour_raster = *(void **)(view + 0x60);
        ui_saved_depth_raster = ui_saved_colour_raster;
        /* RwCamera.depth_raster: the depth raster */
        *(void **)(view + 0x64) = (void *)depth_raster;
        *(void **)(view + 0x60) = (void *)colour_raster;
        rw_sky2_texcache_lock_raster((void *)colour_raster, 1);
        black[3] = 0;
        black[2] = 0;
        black[1] = 0;
        black[0] = 0;
        RwCameraClear(game_view, black, 1);
        ui_raster_replaced = 1;
    }
    if (sub_rect != 0) {
        char *view;
        void *colour;
        void *depth;
        if (ui_saved_raster_a == 0)
            ui_saved_raster_a = RwRasterCreate(0, 0, 0, 2);
        if (ui_saved_raster_b == 0)
            ui_saved_raster_b = RwRasterCreate(0, 0, 0, 1);
        RwRasterSubRaster(ui_saved_raster_a, *(void **)((char *)game_view + 0x60), (void *)sub_rect);
        /* RwCamera.depth_raster: the depth raster */
        RwRasterSubRaster(ui_saved_raster_b, *(void **)((char *)game_view + 0x64), (void *)sub_rect);
        view = (char *)game_view;
        colour = ui_saved_raster_a;
        depth = ui_saved_raster_b;
        *(void **)(view + 0x60) = colour;
        /* RwCamera.depth_raster: the depth raster */
        *(void **)(view + 0x64) = depth;
        ui_raster_swapped = 1;
    }
    if (clear_depth != 0)
        view_clear_depth();
    ui_saved_view_window = GAME_VIEW_FIELD(RwV2d, 0x68);
    ui_saved_frame = GAME_VIEW_FIELD(void *, 0x04);
    ui_saved_view_offset = GAME_VIEW_FIELD(RwV2d, 0x78);
    offset.x = offset.y = 0.0f;    /* the chained form: the original clears both words through one float zero (mtc1+swc1) */
    RwCameraSetViewOffset(game_view, &offset);
    view_copy(&ui_saved_camera, &game_camera);
    camera_reset(&game_camera);
    camera_set_view_window(&game_camera, 0, 60.0f, 60.0f, wide ? 1.14285719f : 1.42857146f);
    /* The six stores in reverse memory order (z, y, x in each corner): written in this order, the
     * compiler's scheduler emits the original's store order. */
    bounds.inf.z = -500.0f;
    bounds.inf.y = -500.0f;
    bounds.inf.x = -500.0f;
    bounds.sup.z = 500.0f;
    bounds.sup.y = 500.0f;
    bounds.sup.x = 500.0f;
    ui_world = RpWorldCreate(&bounds);
    /* 0x3dd000: the engine instance, whose +4 word is RenderWare's current world (ui_draw.h's current_world). The
     * original builds this base once, so the file reads it through the first word's address. */
    engine = (char *)&render_camera;
    ui_saved_world = *(void **)(engine + 4);
    camera_update_view_matrix(&game_camera);
    RpWorldAddCamera(ui_world, game_view);
    ui_light = RpLightCreate(2);
    view_begin_update();
    if (ui_light != 0 && *(void **)(engine + 4) != 0) {
        colour = ui_light_colour;
        RpLightSetColor(ui_light, (RwV3d *)&colour);
        ((RwObject *)ui_light)->flags = 1;
        RpWorldAddLight(ui_world, ui_light);
    }
}
