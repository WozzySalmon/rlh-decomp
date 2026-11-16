/* footprint_puddle_delete 0x1b2b60: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * loop indexes footprint_trails[] directly (one switch case per kind, each storing the wet-feet flag) and the copy
 * is memset(&footprint_trails[i])).
 * Clears every footprint trail tied to the puddle, and the wet-feet flag of
 * the creature (kind 5, 6 or 7) that owned it. */
#include "footprint.h"
#include "actor_kind.h"
#include "save.h"

void footprint_puddle_delete(Actor *puddle)
{
    int i;

    for (i = 0; i < FOOTPRINT_TRAILS; i++) {
        if (footprint_trails[i].puddle != puddle)
            continue;
        switch (footprint_trails[i].creature->kind) {
        case KIND_PLAYER:
            ACTOR_WET_FEET(footprint_trails[i].creature) = 0;
            break;
        case KIND_NPC:
            ACTOR_WET_FEET(footprint_trails[i].creature) = 0;
            break;
        case KIND_CREATURE:
            ACTOR_WET_FEET(footprint_trails[i].creature) = 0;
            break;
        }
        memset(&footprint_trails[i], 0, sizeof(FootprintTrail));
    }
}
