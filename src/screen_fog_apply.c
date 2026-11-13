/* screen_fog_apply 0x1d04b8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Applies the fog's render states: the fog's enable flag, then, while it is
 * on, its type and its colour (the fog colour's three bytes, each scaled as a float by the room's ambient
 * colour and truncated to an int) and the camera's near distance; the far distance goes to the GS
 * (verified from the words; the render state numbers are RenderWare's, inferred). */
#include "camera.h"
#include "camera_scene.h"
#include "screenfx.h"
#include "light.h"
#include "level.h"
#include "renderware.h"
#include "hud.h"
/* The original's own small data: each of these is reached gp-relative, and the fog colour's +1 and +2 references are
 * absolute, so the original knew them here as its file's small globals (the same lines batch w40's view_start_frame
 * 0x1d0398 carries). */
OWN(0x410618, int fog_enabled);         /* the same word camera_scene.h names (set by camera_setup) */
OWN(0x410630, unsigned char fog_colour[3]);   /* the same bytes screenfx.h names (set by fog_set_colour) */
OWN(0x410634, float fog_far);           /* ditto (fog_set_range) */
OWN(0x410638, float fog_near);

/* RenderWare's fog render states (inferred: the numbers are rwRenderState's order in RenderWare 3.6: the
 * enable, the colour and the type). */
#define RW_STATE_FOGENABLE 14
#define RW_STATE_FOGCOLOR 15
#define RW_STATE_FOGTYPE 16

void screen_fog_apply(void)
{
    int red, green, blue;
    int rb, ag;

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
    /* the camera's +0x88 takes the near distance, the GS the far distance's address (verified from the words) */
    GAME_VIEW_FIELD(float, 0x88) = fog_near;
    gs_reg_set(4, (int)&fog_far);
}
