/* door_serialize 0x12aea8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, without the asm that
 * forced d into a register: GCC makes d the pointer at actor+0x168 itself and gives actor s2 and d s3 as the
 * original does).
 * Saves or loads a door's counter (+0x17c) and
 * state (+0x190); a door loaded in state 2 that has a model restarts
 * clip 0x68 (open). Returns the bytes used. */
#include "gameplay.h"

int door_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;
    char *d = ACTOR_DATA(actor);

    buffer += serialize_u32((char *)actor + 0x17c, buffer, mode);
    buffer += serialize_u32((char *)actor + 0x190, buffer, mode);
    if ((mode & 2) && *(int *)(d + 0x28) == 2 && actor->model)
        actor_start_clip(actor, 0x68, 2);
    return buffer - start;
}
