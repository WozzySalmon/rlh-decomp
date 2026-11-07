/* triggers_serialize 0x19ed58: saves (mode bit 0) or loads every trigger's state to/from the buffer: each action's event word, then the pulse counter, the output flag and the inside flag; on a load (mode bit 1) a trigger marked to re-arm is set outside and unpulsed. Returns the bytes used. */
#include "trigger.h"
#include "save.h"

int triggers_serialize(int mode, char *buffer)
{
    char *start = buffer;
    unsigned int i;
    int k;

    if (!trigger_list)
        return 0;
    for (i = 0; i < trigger_list->count; i++) {
        Trigger *trigger = trigger_list->items[i];

        for (k = 0; k < trigger->action_count; k++)
            buffer += serialize_u32(trigger->actions + k * 0x84 + 4, buffer, mode);
        buffer += serialize_u32(&trigger->pulse, buffer, mode);
        buffer += serialize_u32(&trigger->output, buffer, mode);
        buffer += serialize_u32(&trigger->inside, buffer, mode);
        if ((mode & 2) && trigger->rearm) {
            trigger->inside = 0;
            trigger->pulse = 0;
        }
    }
    return buffer - start;
}
