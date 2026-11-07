/* iris_door_serialize 0x1b6160: saves or loads an iris door's counter
 * (+0x17c) and state (+0x190); a door loaded (mode bit 2) in state 2 (open)
 * has its opening set to 1. Returns the bytes used. */
#include "iris_door.h"
#include "gameplay.h"

int iris_door_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32((char *)actor + 0x17c, buffer, mode);
    buffer += serialize_u32((char *)actor + 0x190, buffer, mode);
    if ((mode & 2) && DOOR_DATA(actor)->requested == DOOR_OPEN)
        IRIS_DOOR_DEFORM(actor)->opening = 1.0f;
    return buffer - start;
}
