/* brightness_apply 0x1d09d0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * One frame's overlays and its presentation. When `draw_overlays` is nonzero it draws
 * the screen fade (while it runs or fades out), then, in a cinematic with no menu waiting on it, the letterbox and
 * (while screen05_toggle is set) the subtitle, then the HUD's minigame overlays and the heap report. It then ends
 * the view, draws the brightness overlay while `apply_brightness` is nonzero and the brightness is not 128: a
 * whole-frame rectangle whose three colour bytes are the brightness above 128 (a GS register set to 72) or minus it
 * below (129). Last, once two vblanks have passed, it clears the count, shows the raster on the display and keeps
 * the frame clock's totals (verified from the words; the render state and GS register meanings are inferred). */
#include "screenfx.h"
#include "screen.h"
#include "camera.h"
#include "renderware.h"
#include "ui_draw.h"
#include "cutscene.h"
#include "hud.h"
#include "mem.h"
#include "engine_init.h"
#include "timer_clock.h"
#include "ingame_menu.h"
#include "card.h"
/* The original's own small data: each of these is reached gp-relative here (verified from the words), and the
 * brightness keeps its initial 128 only in the game's copy (OWN is 0 in the match build; the normal build links
 * the game's). */
OWN(0x41061c, int cinematic_mode);      /* the same word screenfx.h names */
OWN(0x410620, float letterbox_amount);  /* ditto */
OWN(0x41063c, float fade_time_left);    /* ditto */
OWN(0x410640, int fade_out);            /* ditto */
OWN(0x40fce4, int menu_wait_cinematic); /* the same word ingame_menu.h names */
OWN(0x410660, int brightness);          /* the same word screen.h names (78 to 178) */
/* Written here twice and read nowhere else in the game (verified: no other reference): the last frame clock total. */
OWN(0x410644, int frame_clock_total);

void brightness_apply(int draw_overlays, int apply_brightness)
{
    if (draw_overlays) {
        if (fade_time_left != 0.0f || fade_out != 0)
            fade_draw();
        if (cinematic_mode != 0 && menu_wait_cinematic == 0) {
            letterbox_draw(letterbox_amount, 0.5f);
            if (screen05_toggle != 0)
                cutscene_draw_subtitle();
        }
        hud_minigame_draw();
        /* the original passes two zero arguments, which the header's `void mem_report_usage(void)` doesn't take
         * (proposal for the lead: the header's prototype) */
        ((void (*)(int, int))mem_report_usage)(0, 0);
    }
    {
        RwRGBA colour;
        int grey_above;
        int grey_below;

        colour.blue = brightness;
        colour.green = brightness;
        colour.red = brightness;
        colour.alpha = 255;
        if (apply_brightness && brightness != 128) {
            if (brightness > 128) {
                /* the original's gs_reg_set returns an int (the compiler's register use shows it; proposal for the lead) */
                ((int (*)(int, int))gs_reg_set)(2, 72);
                grey_above = (unsigned char)brightness - 128;
                colour.alpha = 255;
                colour.blue = grey_above;
                colour.green = grey_above;
                colour.red = grey_above;
            } else {
                ((int (*)(int, int))gs_reg_set)(2, 129);
                grey_below = -128 - (unsigned char)brightness;
                colour.alpha = 255;
                colour.blue = grey_below;
                colour.green = grey_below;
                colour.red = grey_below;
            }
            screen_rect_draw(0, 0, 0, 512, 448, 0.0f, 0.0f, 0.0f, 0.0f, &colour);
        }
    }
    view_end_update();
    while (vblank_count < 2)
        ;
    vblank_count = 0;
    frame_clock_total = clock_accumulate_elapsed();
    RwCameraShowRaster(game_view, (void *)screen_noop_query(), 1);
    frame_clock_total = clock_accumulate_elapsed();
}
