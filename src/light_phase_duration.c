/* light_phase_duration 0x127698: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The length in seconds of animation phase 1..4 of a light; 0 for any other phase. */
#include "light.h"

float light_phase_duration(int phase, LightData *data)
{
    if (phase == 1)
        return data->phase_length[0];
    if (phase == 2)
        return data->phase_length[1];
    if (phase == 3)
        return data->phase_length[2];
    if (phase == 4)
        return data->phase_length[3];
    return 0.0f;
}
