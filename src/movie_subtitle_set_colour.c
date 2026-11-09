/* movie_subtitle_set_colour 0x161db8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores the 64-bit colour the subtitle drawing uses (verified: one gp-relative doubleword store at 0x411248). */
#include "cutscene.h"
#include "movie_subtitle.h"

OWN(0x411248, unsigned long movie_subtitle_colour);

void movie_subtitle_set_colour(unsigned long colour)
{
    movie_subtitle_colour = colour;
}
