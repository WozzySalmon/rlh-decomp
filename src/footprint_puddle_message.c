/* footprint_puddle_message 0x1b2c68: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * 0x33 test wraps the body in an if (message == 0x33) with a final return 0, which puts the return-0 block after
 * the body as the original has it).
 * The puddle actor's message handler. On
 * message 0x33 (a creature stepped in it) it adds a footprint for the creature,
 * uses up the trail's step of wetness and, when under 0.004 is left, zeroes it
 * and sends the creature message 0x32. Returns 1 for 0x33, else 0. */
#include "footprint.h"
#include "system.h"
#include "platform.h"

int footprint_puddle_message(Actor *puddle, Actor *creature, int message, int data)
{
    FootprintTrail *trail;

    if (message == MSG_FOOTSTEP) {
        trail = footprint_trail_for(creature, puddle);
        if (!trail)
            return 1;
        footprint_add(creature, trail, data);
        trail->wetness -= trail->step;
        if ((double)trail->wetness < 0.004) {
            trail->wetness = 0.0f;
            actor_send_message(creature, puddle, MSG_SET_LISTENER, 0, 0);
        }
        return 1;
    }
    return 0;
}
