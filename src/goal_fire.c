/* goal_fire 0x101ee8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, once compiled by the game's
 * own compiler, SN Systems' build, with the bit written as the remainder: 1 << (n % 32)).
 * Fires a goal entity: with goal number n (data +0x38), sets bit 2n of journal_goals (the array of two-bit goal
 * records, 16 goals per word) when data +0x3c is zero (and prints "goal assigned"), else bit 2n+1 ("goal
 * completed"); then sets the entity's state to 2 (verified: disassembly; roles inferred). */
#include "scriptent.h"
#include "journal.h"
#include "system.h"

void goal_fire(Actor *actor)
{
    GoalData *d = (GoalData *)ACTOR_DATA(actor);

    if (d->completed == 0) {
        int n = d->number;

        journal_goals[n / 16] |= 1 << ((n * 2) % 32);
        debug_printf("goal assigned: %d", n);
    } else {
        int n = d->number;

        journal_goals[n / 16] |= 1 << ((n * 2 + 1) % 32);
        debug_printf("goal completed: %d", n);
    }
    ACTOR_STATE(actor) = 2;
}
