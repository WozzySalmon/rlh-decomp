/* vermin_release_one 0x143998: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the group, both
 * slot addresses and the flags written out flat from vermin_groups[index] (not through a group local), and oldest
 * and best assigned after the index test).
 * Of the two vermin in the creature's group, the one that has orbited
 * longest (timer above 5 s) is set growing and tinted red; nothing happens when one is growing
 * already. Takes the creature in a0 and passes it on to vermin_group_find (verified; the
 * disassembly never writes a0, Ghidra shows no argument). */
#include "vermin.h"

void vermin_release_one(Actor *creature)
{
    int index = vermin_group_find(creature);
    Actor **best;
    float oldest;
    int i;

    if (index == VERMIN_GROUP_COUNT)
        return;
    oldest = 0.0f;
    best = 0;
    for (i = 0; i < 2; i++) {
        Actor *v = vermin_groups[index].slots[i].actor;

        if (v != 0) {
            Vermin *vermin = (Vermin *)v;

            if (v->update == vermin_state_grow)
                return;
            if (vermin->timer > oldest) {
                oldest = vermin->timer;
                best = &vermin_groups[index].slots[i].actor;
            }
        }
    }
    if (best != 0 && 5.0f < oldest) {
        Actor *v = *best;

        v->tint = 0xff0000;
        v->update = vermin_state_grow;
    }
}
