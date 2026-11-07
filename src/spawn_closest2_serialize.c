/* spawn_closest2_serialize 0x17ca60: saves or loads the zone's word 1 (actor +0x16c). */
#include "effect.h"
#include "save.h"

int spawn_closest2_serialize(Actor *actor, int mode, char *buffer)
{
    return serialize_u32(&EFFECT_ZONE_DATA(actor)->section, buffer, mode);
}
