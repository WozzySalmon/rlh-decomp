/* water_serialize 0x1e51b0: saves or loads a water actor: the actor base, then its state word (+0x1cc); on load, state 2 (down) clears the visible flag of its grid. Returns the bytes used. */
#include "water.h"

int water_serialize(Actor *actor, int mode, char *buffer)
{
    char *p = buffer;
    WaterData *data = WATER_DATA(actor);

    p += serialize_actor_base(actor, p, mode);
    p += serialize_u32(&data->state, p, mode);
    if (mode & 2) {
        if (data->state == 2)
            water_grids[data->grid - 1].visible = 0;
    }
    return p - buffer;
}
