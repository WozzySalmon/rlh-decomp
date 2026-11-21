/* actor_query_state 0x18fa28: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 133 words, original 133;
 * case-6 compare registers and the answer store).
 * Answers a numbered state question about an actor and writes the answer over the number: message 0x39's value
 * tests (0, at least 1 and under 2, 2), message 0x5a, the attacked-by query for kinds 7, 6 and 5, a flags test and
 * an animation clip test. The roles of the numbers are inferred, the logic verified.
 *
 * The 2026-11-20 removal of the forced match left a register swap. Plain C now assigns the switch value to result
 * as it is read, so result takes v1 and the answer a takes v0, where the old register pin put them. Case 8 writes
 * the answer once before its break as well as at the shared store label, which keeps the case-5/6 branch out of
 * the early shared block. The six gotos and four labels stay for their original block order. The flags and flags2
 * test still reads the adjacent words as one 64-bit word. Five words remain in the case-6 unsigned compare and the
 * answer store, checked in match_check.py --show. */
#include "actor_update.h"
#include "actor_kind.h"

#define CLIP_QUERIED 0xe5   /* the animation clip question 8 asks for (verified) */

void actor_query_state(Actor *actor, int *question)
{
    struct { float value; int answer; } q;
    int a;          /* the answer written to q.answer */
    float value;    /* message 0x39's value, read before the compare */
    int result;   /* the answer returned (the original keeps it in v1) */
    float threshold;

    q.answer = 0;
    q.value = 0.0f;
    switch (result = *question) {
    case 0:    /* dead or deleted */
        q.answer = 0;
        if (ACTOR_HEALTH(actor) <= 0 || (actor->flags & 1)) {
            a = 1;
            result = 1;
            goto answer;
        }
        goto zero;
    case 1:    /* message 0x39's value is 0 */
        actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&q, 0);
        value = q.value;
        a = 1;
        threshold = 0.0f;
        q.answer = a;
        if (value == threshold) {
            result = 1;
            break;
        }
        q.answer = 0;
        result = 0;
        break;
    case 2:    /* it is at least 1 and under 2 */
        actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&q, 0);
        q.answer = 0;
        if (!(q.value >= 1.0f))
            goto zero;
        if (q.value < 2.0f) {
            a = 1;
            result = 1;
        answer:                 /* case 0's yes path lands here */
            q.answer = a;
            break;
        }
        result = 0;
        break;
    case 3:    /* it is 2 */
        actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&q, 0);
        value = q.value;
        a = 1;
        threshold = 2.0f;
        q.answer = a;
        if (value == threshold)
            goto yes;
        q.answer = 0;
    default:
    zero:                       /* the shared no answer (default, cases 0 and 2) */
        result = 0;
        break;
    case 4:    /* message 0x5a answers */
        actor_send_message(actor, 0, MSG_IS_FIRING, (int)&q.answer, 0);
    case 7:
        result = q.answer;
        break;
    case 5:    /* attacked by a kind 7, 6 or 5 actor (the first to answer) */
        a = persist_slot_query(actor, KIND_CREATURE);
        q.answer = a;
        result = a;
        if (result)
            break;
        a = persist_slot_query(actor, KIND_NPC);
        q.answer = a;
        result = a;
        if (result)
            break;
        a = persist_slot_query(actor, KIND_PLAYER);
        result = a;
        goto store;
    case 6:    /* flags2 has bit 2 and not bit 0x10 (read with flags as one 64-bit word) */
        result = (*(unsigned long long *)&actor->flags & 0x1200000000ULL) == 0x200000000ULL;
        a = result;
        goto store;
    case 8:    /* it has an animation record whose clip is 0xe5 */
        a = 0;
        if (actor->anim)
            a = actor->anim->clip == CLIP_QUERIED;
        result = a;
        q.answer = a;
        break;
    store:
        q.answer = a;
        break;
    yes:                        /* case 3's value was 2 */
        result = 1;
    }
    *question = result;
}
