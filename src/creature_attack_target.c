/* creature_attack_target 0x117558: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the data
 * block's address is built once (ACTOR_DATA) and the fields are read off it with the original's int casts, and the
 * state and type constants are pinned to v0 and v1, which is the original's allocation).
 * Gives the creature `target` (0 clears it). In CREATURE_STATE_GUARD_INACTIVE
 * and CREATURE_STATE_GUARD_READY a target whose link actor lacks flags2
 * 0x80 sends CREATURE_STATE_GUARD_READY back through a change-state command
 * 17; otherwise it chooses an attack and enters CREATURE_STATE_ATTACK (a
 * type 26 also sets ai_flags bit 2 or 4 on
 * a bell-shaped draw beyond -0.1 / 0.1). A type 31 with no weapon drops the
 * target. Returns whether it holds a target. */
#include "creature.h"
#include "rand.h"

#define D(type, off) (*(type *)(data + (off)))

int creature_attack_target(Creature *creature, Actor *target)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */
    StateCommand command;
    float roll;
    register int next_state asm("$2");   /* nudge: the original's state constant lives in v0 */
    register int attack_type asm("$3");  /* nudge: and its type constant in v1 */

    if (target) {
        int state = creature->state;
        if (state == CREATURE_STATE_GUARD_INACTIVE || state == CREATURE_STATE_GUARD_READY) {
            if (!(D(CreatureLink *, 0xe4)->actor->flags2 & 0x80) && state == CREATURE_STATE_GUARD_READY) {
                command.command = 17;
                cts_change_actor_state(creature, &command);
                target = 0;
            } else {
                creature_choose_attack(creature, target);
                creature->target = target;
                return target != 0;
            }
        } else if (creature->type == 31 && D(Actor *, 0x74) == 0) {
            D(int, 0x5c) = 0;               /* creature->attack_cache */
            target = 0;
        } else {
            creature_choose_attack(creature, target);
            next_state = CREATURE_STATE_ATTACK;
            creature->state = next_state;
            attack_type = 26;
            if (creature->type == attack_type) {
                roll = rand_bell();
                if (roll < -0.1f)
                    D(int, 0xd0) |= 2;      /* creature->ai_flags */
                else if (roll > 0.1f)
                    D(int, 0xd0) |= 4;
            }
        }
    }
    creature->target = target;
    return target != 0;
}
