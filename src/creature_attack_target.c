/* creature_attack_target 0x117558: gives the creature `target` (0 clears
 * it). In states 14 and 15 a target whose link actor lacks flags2 0x80 sends
 * state 15 back through a change-state command 17; otherwise it chooses an
 * attack and enters state 0x13 (a type 26 also sets ai_flags bit 2 or 4 on
 * a bell-shaped draw beyond -0.1 / 0.1). A type 31 with no weapon drops the
 * target. Returns whether it holds a target. */
#include "creature.h"
#include "rand.h"

int creature_attack_target(Creature *creature, Actor *target)
{
    StateCommand command;
    float roll;

    if (target) {
        int state = creature->state;
        if (state == 14 || state == 15) {
            if (!(creature->link->actor->flags2 & 0x80) && state == 15) {
                command.command = 17;
                cts_change_actor_state(creature, &command);
                target = 0;
            } else {
                creature_choose_attack(creature, target);
                creature->target = target;
                return target != 0;
            }
        } else if (creature->type == 31 && creature->weapon == 0) {
            creature->attack_cache = 0;
            target = 0;
        } else {
            creature_choose_attack(creature, target);
            creature->state = 0x13;
            if (creature->type == 26) {
                roll = rand_bell();
                if (roll < -0.1f)
                    creature->ai_flags |= 2;
                else if (roll > 0.1f)
                    creature->ai_flags |= 4;
            }
        }
    }
    creature->target = target;
    return target != 0;
}
