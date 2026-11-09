/* movie_subtitle_set_scale 0x161dc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores the two scale factors of the subtitle text (verified: gp-relative float stores at 0x40fb54 and 0x40fb58). */
#include "cutscene.h"
#include "movie_subtitle.h"

OWN(0x40fb54, float movie_subtitle_scale_x);
OWN(0x40fb58, float movie_subtitle_scale_y);

void movie_subtitle_set_scale(float x, float y)
{
    movie_subtitle_scale_x = x;
    movie_subtitle_scale_y = y;
}
