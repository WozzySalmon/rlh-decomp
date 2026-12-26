/* door_contact 0x12ae48: Someone touching a closing door asks it to open again (verified). */
#include "door.h"

void door_contact(Actor *actor)
{
    if (ACTOR_STATE(actor) == DOOR_CLOSING)
        DOOR_DATA(actor)->requested = DOOR_OPENING;
}
