/* goal_fire 0x101ee8: UNCHECKED (match_check.py: NO MATCH, 46 words differ, ours 55 words, original 53; the original builds the journal_goals address (lui a3,addiu a3) at the top of each arm, ahead of the divide, and ours schedules it later with other registers; 33 words differed while journal.h declared journal_goals 120 bytes, which the original's address forms elsewhere rule out).
 * Fires a goal entity: with goal number n (data +0x38), sets bit 2n of journal_goals (the array of two-bit goal
 * records, 16 goals per word) when data +0x3c is zero (and prints "goal assigned"), else bit 2n+1 ("goal completed");
 * then sets the entity's state to 2 (verified: disassembly; roles inferred). */
#include "scriptent.h"
#include "journal.h"
#include "system.h"

void goal_fire(Actor *actor)
{
    GoalData *d = (GoalData *)ACTOR_DATA(actor);
    int n = d->number;
    int shift;
    if (d->completed == 0) {
        shift = n * 2;
        journal_goals[n / 16] |= 1 << shift;
        debug_printf("goal assigned: %d", n);
    } else {
        shift = n * 2 + 1;
        journal_goals[n / 16] |= 1 << shift;
        debug_printf("goal completed: %d", n);
    }
    ACTOR_STATE(actor) = 2;
}
