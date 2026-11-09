/* vermin_group_start_dive 0x143a70: puts both vermin of the creature's group into the dive state (class
 * bits 4, update vermin_state_dive). With the creature's +0x234 word set their timer is cleared (they
 * die at once); else a vermin that has lived over 5 s gets a random speed (between the armour record's
 * floats +4 and the mean of +4 and +8) and a timer of 5 to 7, a younger one speed 0 (verified). */
#include "vermin.h"
#include "rand.h"

void vermin_group_start_dive(Actor *creature)
{
    int index = vermin_group_find(creature);
    VerminGroup *group;
    Actor **slot;
    int i;

    if (index == VERMIN_GROUP_COUNT)
        return;
    group = &vermin_groups[index];
    slot = &group->slots[0].actor;
    for (i = 0; i < 2; i++, slot += 2) {
        Actor *v = *slot;

        if (v != 0) {
            Vermin *vermin = (Vermin *)v;

            v->class_flags = 4;
            v->update = vermin_state_dive;
            if (ACTOR_FIELD(creature, int, 0x234) == 0) {
                if (5.0f < vermin->timer) {
                    ActorArmor *armor = ACTOR_ARMOR(creature);

                    vermin->speed = rand_float_range(armor->field_04, armor->field_08 * 0.5f + armor->field_04 * 0.5f);
                    vermin->timer = rand_float_range(1.0f, 2.0f) + 5.0f;
                } else {
                    vermin->speed = 0.0f;
                }
            } else {
                vermin->timer = 0.0f;
            }
        }
    }
}
