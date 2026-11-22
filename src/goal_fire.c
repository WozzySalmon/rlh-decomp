/* goal_fire 0x101ee8: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 53 words, original 53; in the
 * completed arm, the format string's %lo addiu sits before or/sw instead of in debug_printf's delay slot).
 * The forced match's notes: the signed-division idiom, the pinned
 * index and bit-mask source registers, and the format address split so its addiu is the debug_printf delay slot.
 * Fires a goal entity: with goal number n (data +0x38), sets bit 2n of journal_goals (the
 * array of two-bit goal records, 16 goals per word) when data +0x3c is zero (and prints "goal assigned"), else bit
 * 2n+1 ("goal completed"); then sets the entity's state to 2 (verified: disassembly; roles inferred).
 * Written plainly: n / 16 for the word, both format strings as literals. */
#include "scriptent.h"
#include "journal.h"
#include "system.h"

void goal_fire(Actor *actor)
{
    GoalData *d = (GoalData *)ACTOR_DATA(actor);
    int *g;

    if (d->completed == 0) {
        /* nudge: loading n inside each arm gives the original's registers and matches arm 1 */
        int n = d->number;
        g = journal_goals;
        g[n / 16] |= 1 << (n * 2);
        debug_printf("goal assigned: %d", n);
    } else {
        int n = d->number;
        g = journal_goals;
        g[n / 16] |= 1 << (n * 2 + 1);
        debug_printf("goal completed: %d", n);
    }
    ACTOR_STATE(actor) = 2;
}
