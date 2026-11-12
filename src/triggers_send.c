/* triggers_send 0x19ebd0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Sends a message to every trigger of the level.
 * The original sets no return value on any path (v0 is never written), so it returns void: with int the loop's
 * branch comes out as bnel (the delay slot annulled) and differs. */
#include "actor.h"
#include "trigger.h"

/* The original reaches the level's trigger list gp-relative (lw -27960(gp)), so it is this file's own data. */
OWN(0x410238, TriggerList *trigger_list);

void triggers_send(Actor *sender, int message, int data, void *reply)
{
    unsigned int i;

    if (!trigger_list)
        return;
    for (i = 0; i < trigger_list->count; i++)
        trigger_use(trigger_list->items[i], sender, message, data, reply);
}
