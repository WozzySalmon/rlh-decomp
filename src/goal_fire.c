/* goal_fire 0x101ee8: UNCHECKED (match_check.py: NO MATCH, 33 words differ, ours 53 words, original 53; the same
 * instructions in the same registers but for the second arm's -1, which the original keeps in a0 and ours in v1: the
 * original schedules the base address, the -1 and the mask's 1 to the top of each arm, ours the divide first, so
 * every word after +0x20 sits elsewhere).
 * Fires a goal entity: with goal number n (data +0x38), sets bit 2n of journal_goals (the array of two-bit goal
 * records, 16 goals per word) when data +0x3c is zero (and prints "goal assigned"), else bit 2n+1 ("goal completed");
 * then sets the entity's state to 2 (verified: disassembly; roles inferred). The `register` declarations on n and the
 * base pointer are what give the original's registers (n in a1, the base in a3, the mask in a2); without them this
 * compiler puts n in a3 and moves it to a1 before each call. */
#include "scriptent.h"
#include "journal.h"
#include "system.h"

void goal_fire(Actor *actor)
{
    GoalData *d = (GoalData *)ACTOR_DATA(actor);
    register int n = d->number;
    register int *g;
    if (d->completed == 0) {
        g = journal_goals;
        g[n / 16] |= 1 << (n * 2);
        debug_printf("goal assigned: %d", n);
    } else {
        g = journal_goals;
        g[n / 16] |= 1 << (n * 2 + 1);
        debug_printf("goal completed: %d", n);
    }
    ACTOR_STATE(actor) = 2;
}
