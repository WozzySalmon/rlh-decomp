/* swarm_member_free 0x144ca8: UNCHECKED (match_check.py: NO MATCH, 23 words differ, ours 95 words, original 95; same instructions, but the registers of the slot index and the group's byte offset (a1 / a2) and the first state test (v0 / v1) are swapped)
 * Removes a swarm member: tells its hive (data +0x18c) message 0x62, tells its owner actor (+0xa0) message 0x49 (data 1) when its state is 1 or 2, then takes it out of its hive's swarm group: finds its slot, shifts the later members down, drops the count and clears the freed slot; an emptied group is released (owner cleared) (verified from the disassembly; roles inferred). The slot search tests the member before the count, as the original does. */
#include "vermin.h"
#include "actor_update.h"

void swarm_member_free(Actor *actor)
{
    Vermin *m = (Vermin *)actor;
    char *d = (char *)actor + 0x168;
    int reply;
    int g;
    int i;
    int n;

    actor_send_message(*(Actor **)(d + 0x24), actor, 98, 0, 0);
    if (m->state == 1 || m->state == 2) {
        reply = 1;
        actor_send_message(actor->owner, actor, 73, (int)&reply, 0);
    }
    g = swarm_group_find(*(Actor **)(d + 0x24));
    if (g < SWARM_GROUP_COUNT) {
        i = 0;
        while (swarm_groups[g].members[i] != (int)actor && i < swarm_groups[g].count)
            i++;
        if (i < swarm_groups[g].count) {
            n = swarm_groups[g].count - 1;
            for (; i < n; i++)
                swarm_groups[g].members[i] = swarm_groups[g].members[i + 1];
            n = swarm_groups[g].count - 1;
            swarm_groups[g].count = n;
            swarm_groups[g].members[n] = 0;
            if (n == 0)
                swarm_groups[g].owner = 0;
        }
    }
}
