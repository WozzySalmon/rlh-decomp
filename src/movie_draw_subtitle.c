/* movie_draw_subtitle 0x1616a0: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 112 words, original 112; 8 are the two expansions of the 64-bit colour constant (the original splits it as dli 0xfe00, dsll 31, ori, dsll 15, ori; our assembler as lui, dsll 16, ori, dsll 16, ori: same value, probably the game's assembler again), 2 are the order of a lui and an addiu before the first compare)
 * Shows the movie subtitle for the playback time (verified: disassembly; roles inferred): splits time_ms into
 * minutes (/ 60000) and seconds (/ 1000 % 60). With no current subtitle (movie_subtitle_current < 0) prints
 * "Error finding strings.". Else moves on to the next record when its time has come (minutes and seconds not
 * later than the time, its seconds not -1, and the current record not the last), then, if the current
 * record's time has come too, prints its text (or "This is a temporary subtitle." when it has none) at
 * 208, 67 in font 1 with a white colour. Finally prints a single space at 5, 76 (every call). *state is the
 * text system's running value, threaded through the prints. */
#include "cutscene.h"

OWN(0x40fb50, int movie_subtitle_current);

void movie_draw_subtitle(unsigned long time_ms, int *state)
{
    int minutes = (int)(time_ms / 60000);
    int seconds = (int)((time_ms / 1000) % 60);
    int next;

    if (movie_subtitle_current < 0) {
        movie_subtitle_set_font(1);
        movie_subtitle_set_colour(0x3f8000007f7f7f7fUL);
        *state = movie_subtitle_printf(*state, 0, 208, 67, "Error finding strings.");
    } else {
        next = movie_subtitle_current + 1;
        if (!(minutes < movie_subtitles[next].minutes)
            && !(seconds < movie_subtitles[next].seconds)
            && movie_subtitles[next].seconds != -1
            && movie_subtitles[movie_subtitle_current].last == 0)
            movie_subtitle_current = next;
        if (!(minutes < movie_subtitles[movie_subtitle_current].minutes)
            && !(seconds < movie_subtitles[movie_subtitle_current].seconds)
            && movie_subtitles[movie_subtitle_current].seconds != -1
            && movie_subtitle_current >= 0) {
            movie_subtitle_set_font(1);
            movie_subtitle_set_colour(0x3f8000007f7f7f7fUL);
            if (movie_subtitles[movie_subtitle_current].text != 0)
                *state = movie_subtitle_printf(*state, 0, 208, 67, movie_subtitles[movie_subtitle_current].text);
            else
                *state = movie_subtitle_printf(*state, 0, 208, 67, "This is a temporary subtitle.");
        }
    }
    *state = movie_subtitle_printf(*state, 0, 5, 76, " ");
}
