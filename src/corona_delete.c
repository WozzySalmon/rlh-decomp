/* corona_delete 0x1ae938: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees the actor's corona points and clears its active flag, if its pool index is in range (verified from the words; the test is unsigned, index <= 16). */
#include "corona.h"

void corona_delete(Actor *actor)
{
    CoronaData *data = CORONA_DATA(actor);

    if (data->index <= CORONA_MAX) {
        corona_free_points(&coronas[data->index]);
        coronas[data->index].active = 0;
    }
}
