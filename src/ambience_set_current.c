/* ambience_set_current 0x1e9fa0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * When the fifth world light exists, stores the current ambience colour and intensity in
 * the file's own words and gives the light that colour (light_set_ambience_colour, a sibling call). With no light it
 * does nothing, not even the stores (verified: the words). */
#include "light.h"

OWN(0x410954, void *extra_world_light);
OWN(0x41096c, int ambience_current_colour);        /* gp-0x65e4: the packed colour last set (verified: stored here only; role inferred) */
OWN(0x410970, float ambience_current_intensity);   /* gp-0x65e0: the intensity last set (verified: stored here only; role inferred) */

void ambience_set_current(int colour, float intensity)
{
    if (extra_world_light) {
        ambience_current_colour = colour;
        ambience_current_intensity = intensity;
        light_set_ambience_colour(extra_world_light, colour, intensity);
    }
}
