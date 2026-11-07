/* invisible_door_message 0x12dcb0: message 0x47 from a sender whose message
 * is 0x23 sets the door's state (+0x188) to 2; message 0x59 sets it to the
 * supplied value (inferred). Returns 1 for those, else 0. */
#include "gameplay.h"

int invisible_door_message(Actor *actor, int a1, int message, int *data)
{
    int *state = (int *)((char *)actor + 0x168 + 0x20);

    if (message == 0x47) {
        if (data[3] == 0x23)
            *state = 2;
        return 1;
    }
    if (message == 0x59) {
        *state = data[0];
        return 1;
    }
    return 0;
}
