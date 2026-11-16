/* hive_send_attacker 0x145118: UNCHECKED (match_check.py: NO MATCH, 62 words differ, ours 90 words, original 90;
 * the original's two scan loops are peeled differently (first slot tested before the count guard, loop restarts at
 * +1) and its registers differ from the first word on: s4 holds the swarm_groups lui from before the first call)
 * Picks a random member of the hive's swarm group that is not yet attacking and sends it at the target: sets its state to 1 (launch) and its target and returns 1; returns 0 when the hive has no group, the group is empty or every member is attacking (verified from the disassembly; roles inferred). The scan starts at a random slot, runs to the end of the group, then wraps from slot 0 up to the start. */
#include "vermin.h"
#include "rand.h"

#define MEMBER_STATE(g, k) (((Vermin *)swarm_groups[g].members[k])->state)

int hive_send_attacker(Actor *hive, Actor *target)
{
    int g, count, i, j;
    Vermin *m;

    g = swarm_group_find(hive);
    if (g == 4)
        return 0;
    count = swarm_groups[g].count;
    if (count == 0)
        return 0;
    i = rand_int_range(0, count - 1);
    j = i;
    while (MEMBER_STATE(g, j) != 0 && j < count)
        j++;
    if (j < count)
        goto found;
    for (j = 0; j < i; j++)
        if (MEMBER_STATE(g, j) == 0)
            goto found;
    return 0;
found:
    m = (Vermin *)swarm_groups[g].members[j];
    m->attack_target = target;
    m->state = 1;
    return 1;
}
