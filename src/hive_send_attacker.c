/* hive_send_attacker 0x145118: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the count load as
 * a char base advanced by g*72, with the random slot in j and the scan index in i, reproduces every word).
 * Picks a random member of the hive's swarm group that is not yet attacking and sends it at the target: sets its state to 1 (launch) and its target and returns 1; returns 0 when the hive has no group, the group is empty or every member is attacking (verified from the disassembly; roles inferred). The scan starts at a random slot, runs to the end of the group, then wraps from slot 0 up to the start; a wrap find still uses the first scan's slot for the member, as the original does (verified from the disassembly). */
#include "vermin.h"
#include "rand.h"

#define ST(g,k) (((Vermin *)swarm_groups[g].members[k])->state)

int hive_send_attacker(Actor *hive, Actor *target)
{
    int g, count, i, j, k;
    SwarmGroup *grp = swarm_groups;
    Vermin *m;

    g = swarm_group_find(hive);
    { char *p = (char *)grp + 4; p += g * 72; count = *(int *)p; }
    if (g == 4 || count == 0)
        return 0;
    j = rand_int_range(0, count - 1);
    k = j;
    i = j;
    if (ST(g,i) == 0) goto found;
    if (i < count) {
        j = i;
        while (++j < count && ST(g,j) != 0)
            ;
        if (j < count) { k = j; goto found; }
    }
    for (j = 0; j < i && ST(g,j) != 0; j++)
        ;
    if (j < i) goto found;
    return 0;
found:
    m = (Vermin *)swarm_groups[g].members[k];
    m->state = 1;
    m->attack_target = target;
    return 1;
}
