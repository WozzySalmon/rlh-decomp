/* vermin_release_one 0x143998: of the two vermin in the creature's group, the one that has orbited
 * longest (timer above 5 s) is set growing and tinted red; nothing happens when one is growing
 * already. Takes the creature in a0 and passes it on to vermin_group_find (verified; the
 * disassembly never writes a0, Ghidra shows no argument). */
#include "vermin.h"

void vermin_release_one(Actor *creature)
{
    int index = vermin_group_find(creature);
    VerminGroup *group;
    Actor **best = 0;
    Actor **slot;
    float oldest = 0.0f;
    int i;

    if (index == VERMIN_GROUP_COUNT)
        return;
    group = &vermin_groups[index];
    slot = &group->slots[0].actor;
    for (i = 0; i < 2; i++, slot += 2) {
        Actor *v = *slot;

        if (v != 0) {
            Vermin *vermin = (Vermin *)v;

            if (v->update == vermin_state_grow)
                return;
            if (vermin->timer > oldest) {
                oldest = vermin->timer;
                best = slot;
            }
        }
    }
    if (best != 0 && 5.0f < oldest) {
        Actor *v = *best;

        v->update = vermin_state_grow;
        v->tint = 0xff0000;
    }
}
