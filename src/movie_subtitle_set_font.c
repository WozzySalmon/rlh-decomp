/* movie_subtitle_set_font 0x161db0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores the font index the subtitle drawing uses (verified: one gp-relative store at 0x411244). */
#include "cutscene.h"
#include "movie_subtitle.h"

OWN(0x411244, int movie_subtitle_font);

void movie_subtitle_set_font(int font)
{
    movie_subtitle_font = font;
}
