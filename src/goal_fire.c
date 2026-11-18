/* goal_fire 0x101ee8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the signed-division idiom,
 * the pinned index and bit-mask source registers, and the format address split so its addiu is the debug_printf
 * delay slot).
 * Fires a goal entity: with goal number n (data +0x38), sets bit 2n of journal_goals (the
 * array of two-bit goal records, 16 goals per word) when data +0x3c is zero (and prints "goal assigned"), else bit
 * 2n+1 ("goal completed"); then sets the entity's state to 2 (verified: disassembly; roles inferred).
 * The index uses the original's signed-division idiom. The completed arm's format address is split so its addiu
 * lands in the debug_printf delay slot. */
#include "scriptent.h"
#include "journal.h"
#include "system.h"

void goal_fire(Actor *actor)
{
    GoalData *d = (GoalData *)ACTOR_DATA(actor);
    register int n = d->number;
    register int *g;
    if (d->completed == 0) {
        int idx;
        int minus;
        int one;
        int shift;
        int cmp, t;
        g = journal_goals;
        minus = -1;
        asm volatile("" : "=r"(one) : "0"(1)); /* nudge: materialise the mask's 1 after the -1 */
        cmp = minus < n;
        t = n + 15;
        if (cmp) t = n;
        idx = t >> 4;
        shift = n * 2;
        g[idx] |= one << shift;
        debug_printf("goal assigned: %d", n);
    } else {
        register int idx asm("$2");
        int shift;
        int minus;
        register int one asm("$6");
        int mask;
        unsigned int fmt;
        int cmp, t;
        minus = -1;
        g = journal_goals;
        asm volatile("" : "=r"(one) : "0"(1)); /* nudge: materialise the mask's 1 after the -1 */
        cmp = minus < n;
        t = n + 15;
        if (cmp) t = n;
        idx = t >> 4;
        shift = n * 2 + 1;
        mask = one << shift;
        g[idx] |= mask;
        asm volatile("" : "=r"(fmt) : "0"(0x3f0000)); /* nudge: materialise the format address's high half here */
        fmt = fmt + 0x56c8;
        debug_printf((const char *)fmt, n);
    }
    ACTOR_STATE(actor) = 2;
}
