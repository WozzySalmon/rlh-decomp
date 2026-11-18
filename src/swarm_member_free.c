/* swarm_member_free 0x144ca8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the shift
 * loop's bound is written as swarm_groups[g].count - 1 in the for itself, not in a k local, so the loop pass
 * hoists that invariant into a register of its own in the preheader (the original's daddu a2,a0,zero) and count -
 * 1 then sits in a0 with the group byte offset in a2; the state test temporary is pinned to v0).
 * Removes a swarm member: tells its hive (data +0x18c) message 0x62, tells its owner actor (+0xa0) message 0x49 (data 1) when its state is 1 or 2, then takes it out of its hive's swarm group: finds its slot, shifts the later members down, drops the count and clears the freed slot; an emptied group is released (owner cleared) (verified from the disassembly; roles inferred). The slot search tests the member before the count, as the original does. The shift loop's bound is written as `swarm_groups[g].count - 1` in the `for` itself, not in a `k` local: the loop pass then hoists that invariant into a register of its own in the preheader (the original's `daddu a2,a0,zero` before the loop), which is also what puts `count - 1` in a0 and the group's byte offset in a2 at the entry test. `n` is the new count the original recomputes (loading count again) after the shift loop. The state test temporary is pinned to v0: the original tests the state in v0 and the allocator would pick v1. */
#include "vermin.h"
#include "actor_update.h"

void swarm_member_free(Actor *actor)
{
    Vermin *m = (Vermin *)actor;
    char *d = ACTOR_DATA(actor);
    int reply;
    int g;
    int i;
    int n;
    register int st asm("$2"); /* nudge: the original's state test is in v0 */

    actor_send_message(*(Actor **)(d + 0x24), actor, 98, 0, 0);
    st = m->state;
    if (st == 1 || st == 2) {
        reply = 1;
        actor_send_message(actor->owner, actor, 73, (int)&reply, 0);
    }
    g = swarm_group_find(*(Actor **)(d + 0x24));
    if (g < SWARM_GROUP_COUNT) {
        i = 0;
        while (swarm_groups[g].members[i] != (int)actor && i < swarm_groups[g].count)
            i++;
        if (i < swarm_groups[g].count) {
            for (; i < swarm_groups[g].count - 1; i++)
                swarm_groups[g].members[i] = swarm_groups[g].members[i + 1];
            n = swarm_groups[g].count - 1;
            swarm_groups[g].count = n;
            swarm_groups[g].members[n] = 0;
            if (n == 0)
                swarm_groups[g].owner = 0;
        }
    }
}
