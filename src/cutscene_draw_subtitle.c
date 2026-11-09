/* cutscene_draw_subtitle 0x161328: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Draws the current cutscene subtitle at the bottom of the screen, or a placeholder when it has none, while the
 * speaking actor's voice line is alive (verified: disassembly, matching trial). Uses font 0, the clip box
 * 10, 15, 450, 750, white text; a line of 43 characters or more starts 7 pixels higher (y 393 instead of 400).
 * The first read of the subtitle number is lui + lw and the later ones gp-relative: the word has two names
 * here (cutscene_audio_index_abs, cutscene_audio_index; trial finding, unnatural: probably the file boundary
 * is elsewhere). The lines are re-read from the table each time, as the original does. */
#include "cutscene.h"
#include "text.h"
#include "ui_draw.h"
#include "system.h"

OWN(0x40fb7c, int cutscene_audio_index);
OWN(0x40fb80, void *cutscene_current_actor);

void cutscene_draw_subtitle(void)
{
    font_current = 0;
    text_set_clip(10, 15, 450, 750);
    {
        unsigned char colour[4] = { 255, 255, 255, 255 };   /* white; the initialiser lives at 0x40fb70 */

        text_set_colour(colour);
    }
    if (cutscene_subtitles[cutscene_audio_index_abs] != 0) {
        if (strlen(cutscene_subtitles[cutscene_audio_index_abs]) >= 43)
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
