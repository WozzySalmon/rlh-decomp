/* goal_fire 0x101ee8: UNCHECKED (match_check.py: NO MATCH, 33 words differ, ours 53 words, original 53; the table
 * address, the 1 and the format string's address are built in another order (the original builds the table address
 * and the 1 first, and splits the format address around the store, its low half in the call's delay slot), and the
 * completed arm's -1 and shift sit in other registers; the old file's register pins, its explicit sign test and a
 * raw format address got the match; 2026-11-20: was a forced match, its two register pins and three empty asms
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the signed-division idiom, the pinned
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
    int n = d->number;
    int *g;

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
