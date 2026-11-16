/* camera_set_view_window 0x19fdf0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, its own
 * gp-relative game_view; a 16-byte video-mode buffer (the original's frame); the rect test written width > height;
 * local.y = 0 before local.x = 0).
 * Sets the game view's window from two angles in degrees (the tangents of half of each) and either an aspect ratio
 * (video mode flag 1) or a rectangle (`rect`: x, y, width, height; null: the raster's), the longer side keeping
 * the first tangent. */
#include "camera.h"
#include "system.h"
#include "renderware.h"

OWN(0x410244, void *game_view);   /* gp-relative in the original (own_fix.py) */

/* The first four words of RwVideoMode: the original's frame has only these,
 * its window rectangle right after them, though the library fills the whole
 * 0x18 bytes, over the words that follow (verified: the target's sp offsets,
 * which this call's buffer sizes). */
typedef struct VideoModeHead { int width, height, depth, flags; } VideoModeHead;

void camera_set_view_window(Camera *camera, WindowRect *rect, float fov_x, float fov_y, float aspect)
{
    VideoModeHead info;
    WindowRect local;
    RwV2d window;
    float tan_x, tan_y;

    /* The first tangent is used as it is: 0x19fe60 is `mov.s $f22, $f0` on
     * the disc (verified, the ELF). Savestates made with PCSX2's widescreen
     * patch hold `div.s $f22, $f0, $f30` there, dividing by the 0.75 the
     * patch also loads in camera_setup; that is the patch, not the game. */
    if (!game_view)
        return;
    camera->fov = fov_x;
    tan_x = dptofp(tan(fptodp(fov_x * 0.5f * 0.017453292f)));
    tan_y = dptofp(tan(fptodp(fov_y * 0.5f * 0.017453292f)));
    RwEngineGetVideoModeInfo((RwVideoMode *)&info, RwEngineGetCurrentVideoMode());
    if (!rect) {
        if (info.flags & 1) {
            local.width = info.width;
            local.height = info.height;
        } else {
            RwRaster *raster = *(RwRaster **)((char *)game_view + 0x60);

            local.width = raster->width;
            local.height = raster->height;
        }
        local.y = 0;
        local.x = 0;
        rect = &local;
    }
    if (info.flags & 1) {
        window.x = tan_x;
        window.y = tan_y / aspect;
    } else if (rect->width > rect->height) {
        window.x = tan_x;
        window.y = (float)rect->height * tan_y / (float)rect->width;
    } else {
        window.y = tan_y;
        window.x = (float)rect->width * tan_x / (float)rect->height;
    }
    RwCameraSetViewWindow(game_view, &window);
}
