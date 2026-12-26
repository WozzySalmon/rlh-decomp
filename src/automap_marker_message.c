/* automap_marker_message 0x12dd88: Message 1 fires the marker and returns 1; any other message returns 0 (verified). */
#include "gameplay.h"

int automap_marker_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    if (message != MSG_START)
        return 0;
    automap_marker_fire(actor);
    return 1;
}
