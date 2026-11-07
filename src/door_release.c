/* door_release 0x12ae98: clears the word at +0xc of the door's body
 * record (the wall callback, as for the invisible door; inferred). */
#include "door.h"

void door_release(Actor *actor)
{
    *(int *)((char *)ACTOR_BODY(actor) + 0xc) = 0;
}
