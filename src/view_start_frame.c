/* view_start_frame 0x1d0398: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Starts a drawing frame: clears this file's frame marker, rebuilds the camera's world
 * matrix from its view, and, when its argument is nonzero, clears the view; then it begins the camera's update and,
 * while the fog is on, sets the fog's render states (the colour is the fog colour's three bytes, each scaled as a
 * float by the room's ambient colour and truncated to an int), stores its near distance at the camera's +0x88 and
 * hands its far distance to the GS (verified from the words; the render state numbers are RenderWare's, inferred). */
#include "camera.h"
#include "camera_scene.h"
#include "screenfx.h"
#include "light.h"
#include "level.h"
#include "renderware.h"
#include "hud.h"
/* The original's own small data: each of these is reached gp-relative, and the fog colour's +1 and +2 references are
 * absolute, so the original knew them here as its file's small globals (defined in the file, as common symbols). */
OWN(0x410614, int view_frame_marker);   /* cleared at the start of every frame; nothing else in the game reads it (open) */
OWN(0x410618, int fog_enabled);         /* the same word camera_scene.h names (set by camera_setup) */
OWN(0x410630, unsigned char fog_colour[3]);   /* the same bytes screenfx.h names (set by fog_set_colour) */
OWN(0x410634, float fog_far);           /* ditto (fog_set_range) */
OWN(0x410638, float fog_near);

/* RenderWare's render states (inferred: the numbers are rwRenderState's order in RenderWare 3.6, and the three calls
 * set the fog's enable, its colour and its type). */
#define RW_STATE_FOGENABLE 14
#define RW_STATE_FOGCOLOR 15
#define RW_STATE_FOGTYPE 16

void view_start_frame(int clear_view)
{
    int red, green, blue;
    int rb, ag;

    view_frame_marker = 0;
    camera_update_view_matrix(&game_camera);
    if (clear_view)
        view_clear();
    view_begin_update();
    RwRenderStateSet(RW_STATE_FOGENABLE, fog_enabled);
    if (!fog_enabled)
        return;
    RwRenderStateSet(RW_STATE_FOGTYPE, 1);
    /* each byte widened, scaled as a float and truncated to an int (the original's cvt.s.w and trunc.w.s) */
    red = fog_colour[0] * room_ambient_colour[0];
    green = fog_colour[1] * room_ambient_colour[1];
    blue = fog_colour[2] * room_ambient_colour[2];
    rb = (red << 16) | blue;
    ag = (green << 8) | 0xff000000;
    RwRenderStateSet(RW_STATE_FOGCOLOR, rb | ag);
    /* the camera's +0x88 sits beside level_change's fog constants at +0x8c and +0x90, so it is RenderWare's
     * camera-side fog start (inferred: the store is verified, the field's meaning comes from level_change) */
    GAME_VIEW_FIELD(float, 0x88) = fog_near;
    gs_reg_set(4, (int)&fog_far);
}
