/* movie_draw_subtitle 0x1616a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Shows the movie subtitle for the playback time (verified: disassembly; roles inferred): splits time_ms into
 * minutes (/ 60000) and seconds (/ 1000 % 60). With no current subtitle (movie_subtitle_current < 0) prints
 * "Error finding strings.". Else moves on to the next record when its time has come (minutes and seconds not
 * later than the time, its seconds not -1, and the current record not the last), then, if the current
 * record's time has come too, prints its text (or "This is a temporary subtitle" when it has none) at
 * 208, 67 in font 1 with a white colour. Finally prints a single space at 5, 76 (every call). *state is the
 * text system's running value, threaded through the prints. */
#include "cutscene.h"

OWN(0x40fb50, int movie_subtitle_current);

void movie_draw_subtitle(unsigned long time_ms, int *state)
{
    int minutes = (int)(time_ms / 60000);
    int seconds = (int)((time_ms / 1000) % 60);
    if (movie_subtitle_current < 0) {
        movie_subtitle_set_font(1);
        movie_subtitle_set_colour(0x3f8000007f7f7f7fUL);
        *state = movie_subtitle_printf(*state, 0, 208, 67, "Error finding strings.");
    } else {
        if (!(minutes < movie_subtitles[movie_subtitle_current + 1].minutes)
            && !(seconds < movie_subtitles[movie_subtitle_current + 1].seconds)
            && movie_subtitles[movie_subtitle_current + 1].seconds != -1
            && movie_subtitles[movie_subtitle_current].last == 0)
            movie_subtitle_current = movie_subtitle_current + 1;
        if (!(minutes < movie_subtitles[movie_subtitle_current].minutes)
            && !(seconds < movie_subtitles[movie_subtitle_current].seconds)
            && movie_subtitles[movie_subtitle_current].seconds != -1
            && movie_subtitle_current >= 0) {
            movie_subtitle_set_font(1);
            movie_subtitle_set_colour(0x3f8000007f7f7f7fUL);
            if (movie_subtitles[movie_subtitle_current].text != 0)
                *state = movie_subtitle_printf(*state, 0, 208, 67, movie_subtitles[movie_subtitle_current].text);
            else
                *state = movie_subtitle_printf(*state, 0, 208, 67, "This is a temporary subtitle");
        }
    }
    *state = movie_subtitle_printf(*state, 0, 5, 76, " ");
}
