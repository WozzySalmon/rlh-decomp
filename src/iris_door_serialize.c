/* iris_door_serialize 0x1b6160: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the state and the
 * deform index read off the door data block base (s3 = actor+0x168), and the deform found with pointer arithmetic
 * so the index register takes the sum).
 * Saves or loads an iris door's first trigger word
 * (+0x17c) and requested state (+0x190); a door loaded (mode bit 2) in state 2 (open)
 * has its opening set to 1. Returns the bytes used. */
#include "iris_door.h"
#include "gameplay.h"

int iris_door_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;
    DoorData *data = DOOR_DATA(actor);
    IrisDoorDeform *deform;

    buffer += serialize_u32((char *)&data->flag_a, buffer, mode);
    buffer += serialize_u32((char *)&data->requested, buffer, mode);
    if ((mode & 2) && data->requested == DOOR_OPEN) {
        deform = iris_door_deforms + *(int *)((char *)data + 0x78);
        deform->opening = 1.0f;
    }
    return buffer - start;
}
