/* armor_charger_serialize 0x12fa98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * buffer is advanced by the bytes written and the result is the difference from its saved start, so the original
 * keeps a second pointer (s4)).
 * Saves or loads the charger's remaining charge (+0x1a4); when loading (mode bit 2) a charger with no charge left
 * changes to its used model (+0x1a0) and state 2. Returns the bytes used. */
#include "gameplay.h"

int armor_charger_serialize(Actor *actor, int mode, char *buffer)
{
    int *d = (int *)(ACTOR_DATA(actor));
    char *start = buffer;

    buffer += serialize_u32(&d[0x3c / 4], buffer, mode);
    if ((mode & 2) && d[0x3c / 4] == 0) {
        actor_change_model(actor, d[0x38 / 4]);
        ACTOR_STATE(actor) = 2;
    }
    return buffer - start;
}
