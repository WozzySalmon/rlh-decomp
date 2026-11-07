/* footprint_puddle_message 0x1b2c68: the puddle actor's message handler. On
 * message 0x33 (a creature stepped in it) it adds a footprint for the creature,
 * uses up the trail's step of wetness and, when under 0.004 is left, zeroes it
 * and sends the creature message 0x32. Returns 1 for 0x33, else 0. */
#include "footprint.h"
#include "system.h"
#include "platform.h"

int footprint_puddle_message(Actor *puddle, Actor *creature, int message, int data)
{
    FootprintTrail *trail;

    if (message != 0x33)
        return 0;
    trail = footprint_trail_for(creature, puddle);
    if (!trail)
        return 1;
    footprint_add(creature, trail, data);
    trail->wetness -= trail->step;
    if ((double)trail->wetness < 0.004) {
        trail->wetness = 0.0f;
        actor_send_message(creature, puddle, 0x32, 0, 0);
    }
    return 1;
}
