/* boss58_enter_retreat 0x109a68: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Puts boss 0x58 into its retreat state CREATURE_STATE_BOSS58_RETREAT: picks a random 7.0 to 9.0 into boss58_point_x (the port's note
 * says seconds, inferred), clears the boss phase word (+0x258), goes idle, sets flag 0x80000000 and installs
 * boss58_retreat_contact_bounce at Actor.on_contact (verified: the stores and calls; roles inferred). */
#include "creature_update.h"
#include "rand.h"

void boss58_enter_retreat(Creature *creature)
{
    char *data = ACTOR_DATA(creature);   /* the creature's data block, as the original works from it */

    creature->state = CREATURE_STATE_BOSS58_RETREAT;
    boss58_point_x = rand_float_range(7.0f, 9.0f);
    *(int *)(data + 0xf0) = 0;   /* Creature.boss_phase (+0x258) */
    actor_start_idle((Actor *)creature);
    creature->flags |= 0x80000000;
    ((Actor *)creature)->on_contact = (void *)boss58_retreat_contact_bounce;
}
