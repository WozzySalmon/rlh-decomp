/* goal_fire 0x101ee8: matches word for word in plain C, but only with a loop that never goes round and dead branches: kept
 * here as evidence, not as what was written (2026-12-24). See script_run_actions.c beside it: the same statement, the same
 * trace. src/goal_fire.c has the plain text, 3 words off. The mask is worked out inside the loop, and the dead branch in it
 * leaves an instruction that does nothing between the load and the `or`, which gives the original's registers. */
#include "scriptent.h"
#include "journal.h"
#include "system.h"

void goal_fire(Actor *actor)
{
    GoalData *d = (GoalData *)ACTOR_DATA(actor);

    if (d->completed == 0) {
        int n = d->number;

        journal_goals[n / 16] |= 1 << (n * 2);
        debug_printf("goal assigned: %d", n);
    } else {
        int n = d->number;
        int z = 0, k = 0;
        int *p = 0;
        int m = 0;

        p = &journal_goals[n / 16];
        do {
            m = 1 << (n * 2 + 1);
            if (k)
                actor = 0;
            k = z;
        } while (z);
        *p |= m;
        if (k)
            m = 0;
        debug_printf("goal completed: %d", n);
    }
    ACTOR_STATE(actor) = 2;
}
