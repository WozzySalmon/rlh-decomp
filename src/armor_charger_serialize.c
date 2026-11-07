/* armor_charger_serialize 0x12fa98: saves or loads the charger's remaining charge (+0x1a4); when loading (mode bit 2) a charger with no charge left changes to its used model (+0x1a0) and state 2. Returns the bytes used. */
#include "gameplay.h"

int armor_charger_serialize(Actor *actor, int mode, char *buffer)
{
    int *d = (int *)((char *)actor + 0x168);
    int used = serialize_u32(&d[0x3c / 4], buffer, mode);

    if ((mode & 2) && d[0x3c / 4] == 0) {
        actor_change_model(actor, d[0x38 / 4]);
        ACTOR_STATE(actor) = 2;
    }
    return used;
}
