/* examine_serialize 0x101e78: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads the examine object's first-play flag and its armed flag. */
#include "container.h"

int examine_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;
    ExamineData *d = EXAMINE_DATA(actor);

    buffer += serialize_u32(&d->played, buffer, mode);
    buffer += serialize_u32(&d->armed, buffer, mode);
    return buffer - start;
}
