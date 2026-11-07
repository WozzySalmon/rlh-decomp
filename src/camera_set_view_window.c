/* camera_set_view_window 0x19fdf0: sets the game view's window from two angles in degrees (the tangents of half of each) and either an aspect ratio (video mode flag 1) or a rectangle (`rect`: x, y, width, height; null: the raster's), the longer side keeping the first tangent. */
#include "camera.h"
#include "system.h"

/* RenderWare's RwVideoMode: 0x18 bytes, which the library fills whole (verified: the width, height and flags are read from +0, +4, +0xc). */
typedef struct VideoModeInfo { int width, height, depth, flags, refresh_rate, format; } VideoModeInfo;
typedef struct WindowRect { int x, y, width, height; } WindowRect;
typedef struct RasterSize { char unknown_00[0x0c]; int width, height; } RasterSize;
typedef struct ViewWindow { float x, y; } ViewWindow;

int RwEngineGetCurrentVideoMode(void);
void RwEngineGetVideoModeInfo(VideoModeInfo *info, int mode);
void RwCameraSetViewWindow(void *camera, ViewWindow *window);

void camera_set_view_window(Camera *camera, WindowRect *rect, float fov_x, float fov_y, float aspect)
{
    VideoModeInfo info;
    WindowRect local;
    ViewWindow window;
    float tan_x, tan_y, divisor;

    /* The first tangent is divided by f30, which the original never sets:
     * it is the caller's value (0.75 in the replays), read here before
     * anything can change it (verified: the disassembly's divide at
     * 0x19fe60, which Ghidra shows as a move; x = 0.7698 for 60 degrees). */
    __asm__ volatile("mov.s %0, $f30" : "=f"(divisor));

    if (!game_view)
        return;
    camera->fov = fov_x;
    tan_x = dptofp(tan(fptodp(fov_x * 0.5f * 0.017453292f))) / divisor;
    tan_y = dptofp(tan(fptodp(fov_y * 0.5f * 0.017453292f)));
    RwEngineGetVideoModeInfo(&info, RwEngineGetCurrentVideoMode());
    if (!rect) {
        if (info.flags & 1) {
            local.width = info.width;
            local.height = info.height;
        } else {
            RasterSize *raster = *(RasterSize **)((char *)game_view + 0x60);

            local.width = raster->width;
            local.height = raster->height;
        }
        local.x = 0;
        local.y = 0;
        rect = &local;
    }
    if (info.flags & 1) {
        window.x = tan_x;
        window.y = tan_y / aspect;
    } else if (rect->height < rect->width) {
        window.x = tan_x;
        window.y = (float)rect->height * tan_y / (float)rect->width;
    } else {
        window.y = tan_y;
        window.x = (float)rect->width * tan_x / (float)rect->height;
    }
    RwCameraSetViewWindow(game_view, &window);
}
