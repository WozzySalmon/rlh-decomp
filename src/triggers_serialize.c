/* triggers_serialize 0x19ed58: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the list
 * check is one if around the loop so every exit ends at the single return buffer - start (the early exits return 0
 * for free), the action walk steps a pointer by 0x84 under an unsigned counter, trigger_list is the file's own
 * gp-relative data (OWN), and the re-arm clears pulse before inside).
 * Saves (mode bit 0) or loads every trigger's state to/from the buffer: each action's event word, then the pulse
 * counter, the output flag and the inside flag; on a load (mode bit 1) a trigger marked to re-arm is set outside
 * and unpulsed. Returns the bytes used. */
#include "trigger.h"
#include "save.h"

OWN(0x410238, TriggerList *trigger_list);   /* trigger.h names it; the original reaches it gp-relative, so it is this file's own */

int triggers_serialize(int mode, char *buffer)
{
    char *start = buffer;
    unsigned int i;
    unsigned int k;

    if (trigger_list) {
        for (i = 0; i < trigger_list->count; i++) {
            Trigger *trigger = trigger_list->items[i];
            char *action = trigger->actions;

            for (k = 0; k < (unsigned int)trigger->action_count; k++) {
                buffer += serialize_u32(action + 4, buffer, mode);
                action += 0x84;
            }
            buffer += serialize_u32(&trigger->pulse, buffer, mode);
            buffer += serialize_u32(&trigger->output, buffer, mode);
            buffer += serialize_u32(&trigger->inside, buffer, mode);
            if ((mode & 2) && trigger->rearm) {
                trigger->pulse = 0;
                trigger->inside = 0;
            }
        }
    }
    return buffer - start;
}
