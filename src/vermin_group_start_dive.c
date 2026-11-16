/* vermin_group_start_dive 0x143a70: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * creature's and each vermin's fields are read through their +0x168 bases, the slots are walked by a count-down
 * loop, the class value is a local set before that count, the speed's mean is written with the field_08 product
 * first, and the slot base is built as the symbol plus the index times the group size plus 12).
 * Puts both vermin of the creature's group into the dive state (class
 * bits 4, update vermin_state_dive). With the creature's +0x234 word set their timer is cleared (they
 * die at once); else a vermin that has lived over 5 s gets a random speed (between the armour record's
 * floats +4 and the mean of +4 and +8) and a timer of 5 to 7, a younger one speed 0 (verified).
 * The creature's and each vermin's own words are read through their +0x168 bases (addiu s4,creature,360,
 * lw 204(s4); addiu s0,vermin,360, timer at 32(s0), speed at 48(s0)), the two slots are walked by a
 * count-down loop of one pass per slot, and the class value is a local set before it (the original's
 * addiu s5,zero,4 comes before the count's addiu s2,zero,1). */
#include "vermin.h"
#include "rand.h"

void vermin_group_start_dive(Actor *creature)
{
    char *cd = ACTOR_DATA(creature);
    int index = vermin_group_find(creature);
    VerminGroup *group;
    Actor **slot;
    int dive_flags;
    /* nudge: the original keeps the slot count in s2 and the creature in s3 */
    register int i asm("$18");

    if (index == VERMIN_GROUP_COUNT)
        return;
    group = &vermin_groups[index];
    dive_flags = 4;
    i = 1;
    slot = (Actor **)((char *)vermin_groups + index * sizeof(VerminGroup) + 12);
    do {
        Actor *v = *slot;

        if (v != 0) {
            char *vd = ACTOR_DATA(v);

            v->class_flags = dive_flags;
            v->update = vermin_state_dive;
            if (*(int *)(cd + 0xcc) != 0) {
                *(float *)(vd + 0x20) = 0.0f;
            } else if (5.0f < *(float *)(vd + 0x20)) {
                ActorArmor *armor = ACTOR_ARMOR(creature);

                *(float *)(vd + 0x30) = rand_float_range(armor->field_04, armor->field_08 * 0.5f + armor->field_04 * 0.5f);
                *(float *)(vd + 0x20) = rand_float_range(1.0f, 2.0f) + 5.0f;
            } else {
                *(float *)(vd + 0x30) = 0.0f;
            }
        }
        i--;
        slot += 2;
    } while (i >= 0);
}
