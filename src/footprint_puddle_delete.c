/* footprint_puddle_delete 0x1b2b60: clears every footprint trail tied to the
 * puddle, and the wet-feet flag of the creature (kind 5, 6 or 7) that owned it. */
#include "footprint.h"
#include "save.h"

void footprint_puddle_delete(Actor *puddle)
{
    int i;

    for (i = 0; i < FOOTPRINT_TRAILS; i++) {
        FootprintTrail *t = &footprint_trails[i];

        if (t->puddle != puddle)
            continue;
        if (t->creature->kind == 5 || t->creature->kind == 6 || t->creature->kind == 7)
            ACTOR_WET_FEET(t->creature) = 0;
        memset(t, 0, sizeof(FootprintTrail));
    }
}
