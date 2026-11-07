/* persist_data_size 0x1cc6a8: saves or loads the level's persistent data
 * in order (the voice counter, trigger flags, actors, path actions,
 * triggers, automap), prints the size and returns it. */
#include "save.h"
#include "system.h"
#include "automap.h"
#include "path.h"

int persist_data_size(char *buffer, int size, int mode)
{
    char *p = buffer;

    p += serialize_u32(&voice_owner_counter, p, mode);
    p += trigger_flags_serialize(mode, (unsigned char *)p);
    p += actors_serialize(mode, p);
    p += path_actions_serialize(mode, p);
    p += triggers_serialize(mode, p);
    p += automap_persist(mode, p);
    debug_printf("persist_data_size: %d", p - buffer);
    return p - buffer;
}
