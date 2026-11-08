/* cutscene_draw_subtitle 0x161328: matching trial (MATCH, 2026-11-08). Draws the current cutscene subtitle (or a
 * placeholder when it has none) at the bottom of the screen while the speaking voice line is alive. */
#include "text.h"
#include "ui_draw.h"

extern char *cutscene_subtitles[2000];   /* 0x2ddb08 */
extern int cutscene_audio_index_extern;     /* 0x40fb7c seen as a non-gp extern by the first read: two names for one word reproduce the bytes (fidelity hack, see results-C.md) */
static int cutscene_audio_index;     /* 0x40fb7c */
static void *cutscene_current_actor; /* 0x40fb80 */
extern unsigned char text_font_in_use;   /* 0x410410 (font_current in text.h) */

extern int voice_line_alive(void *actor);   /* 0x155d78 */
extern unsigned int strlen(const char *s);

void cutscene_draw_subtitle(void)
{
    text_font_in_use = 0;
    text_set_clip(10, 15, 450, 750);
    {
        unsigned char colour[4] = { 255, 255, 255, 255 };   /* white; the initialiser lives at 0x40fb70 */

        text_set_colour(colour);
    }
    if (cutscene_subtitles[cutscene_audio_index_extern] != 0) {
        if (strlen(cutscene_subtitles[cutscene_audio_index_extern]) >= 43)
            text_from_fb_x(15, 393);
        else
            text_from_fb_x(15, 400);
        if (voice_line_alive(cutscene_current_actor))
            text_layout(cutscene_subtitles[cutscene_audio_index], 0, 4, 1, 0.95f, 0);
    } else {
        text_from_fb_x(15, 400);
        if (voice_line_alive(cutscene_current_actor))
            text_layout("This is a temporary subtitle.", 0, 4, 1, 0.95f, 0);
    }
}
