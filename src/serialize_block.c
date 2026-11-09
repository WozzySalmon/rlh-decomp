/* serialize_block 0x1cc268: saves an actor reference as the actor's id
 * (+0x28; 0 for none). Loading (mode bit 1) with an id searches the actor
 * list for it and relinks the pointer; no match leaves it as it was
 * (verified). Returns the bytes used. */
#include "save.h"

int serialize_block(Actor **field, char *buffer, int mode)
{
    int id;
    int used;
    int i;

    id = *field ? OFS(*field, int, 0x28) : 0;
    used = serialize_u32(&id, buffer, mode);
    if ((mode & 2) && id) {
        for (i = 0; i < *actor_list_count; i++) {
            if (OFS(actor_list_at(&actor_list_pool, i), int, 0x28) == id)
                *field = actor_list_at(&actor_list_pool, i);
        }
    }
    return used;
}
