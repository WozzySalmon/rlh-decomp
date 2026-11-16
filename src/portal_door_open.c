/* portal_door_open 0x12ae68: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * 1 when a door's state is 0, 0x10 or 0x8004, so the portal it fills counts as open for drawing and visibility. */
#include "door.h"

int portal_door_open(Actor *door)
{
    int state = ACTOR_STATE(door);

    if (state == 0 || state == DOOR_LOCKED_CLOSING || state == 16)
        return 1;
    return 0;
}
