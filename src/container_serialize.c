/* container_serialize 0x101288: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads the container's state and its pending actor; when loading a
 * container that is opening or open (state 2 or 3) with a model, it restarts clip 0x68 (flags 0x806). */
#include "container.h"

int container_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;
    int state = ACTOR_STATE(actor);

    buffer += serialize_u32(&state, buffer, mode);
    buffer += serialize_u32(&CONTAINER_DATA(actor)->pending_decl, buffer, mode);
    ACTOR_STATE(actor) = state;
    if (mode & 2) {
        if ((unsigned int)(state - 2) < 2 && actor->model)
            actor_start_clip(actor, 0x68, 0x806);
    }
    return buffer - start;
}
