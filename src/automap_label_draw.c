/* automap_label_draw 0x167168: byte for byte the original's (match_check.py: MATCH, 2026-11-18). What it took:
 * - the automap globals as fields of automap_floor_table (automap.h), reached from one base register;
 * - the turn into map space as automap_to_map (automap.h), the inline function automap_locks_draw uses too
 *   (verified: the two functions' words for it are the same but for registers and stack offsets);
 * - the screen step as a second inline function, so its in and out vectors take the stack slots the first one's
 *   vectors used (the original's in sits at sp+80 like the turn's v, and out at sp+96 like its axis);
 * - delta, a vector the original computes and never reads (verified: its three stores at sp+64..72; the turn's
 *   zero is then reloaded from its z, which is why the original reads 0.0 from the stack there).
 * Draws one automap label at a map position (rewritten in place into the turned map position): the position is
 * shifted by 256 on x and z, z negated, moved by the floor object's frame and turned half a turn about x and then
 * y, then put through the map's scale and pan and the game view's matrix to a frame-buffer x and y for the text
 * (verified: disassembly). */
#include "automap.h"
#include "text.h"
#include "camera.h"

static __inline__ void automap_label_put(char *text, RwV3d *position, RwMatrix *view, int raster_width,
                                         int raster_height)
{
    RwCamera *camera = game_view;
    RwV3d in;
    RwV3d out;
    float scale;

    scale = automap_floor_table.scale * 10.0f;
    *view = camera->view_matrix;
    in.z = 0.0f;
    in.x = scale * (automap_floor_table.pan_x - position->x);
    in.y = scale * (automap_floor_table.pan_y - position->z);
    RwV3dTransformPoints(&out, &in, 1, view);
    out.x = (out.x + 0.5f) * (float)raster_width / 0.8f;
    out.y = (out.y + 0.5f) * (float)raster_height;
    text_from_fb_x((short)(int)out.x, (short)(int)out.y);
    text_layout(text, 0, 0, 0, 0, 1.0f);
}

void automap_label_draw(char *text, RwV3d *position)
{
    RwMatrix view;
    RwCamera *camera = game_view;
    int raster_width = ((RwRaster *)camera->raster)->width;
    int raster_height = ((RwRaster *)camera->raster)->height;
    RwV3d delta;   /* computed and never read (verified: the original's dead stores) */

    delta.x = position->x - automap_floor_table.pan_x;
    delta.y = position->z - automap_floor_table.pan_y;
    delta.z = 0.0f;
    automap_to_map(position);
    automap_label_put(text, position, &view, raster_width, raster_height);
}
