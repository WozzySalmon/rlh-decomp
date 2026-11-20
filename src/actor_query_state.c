/* actor_query_state 0x18fa28: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 132 words, original 133;
 * the result is kept in v0 where the original has v1, so each yes path's set-up and branch swap places (one word
 * longer there); 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: the answer keeps its own local (v0), the result is pinned to v1, six gotos with four
 * labels stay, and flags with flags2 are read as one 64-bit word.
 * Answers a numbered state question about an actor and writes the answer over the number: message 0x39's value
 * tests (0, at least 1 and under 2, 2), message 0x5a, the attacked-by query for kinds 7, 6 and 5, a flags test and
 * an animation clip test. The roles of the numbers are inferred, the logic verified.
 *
 * Six gotos stay, each needed for the match (words that differ without it): goto answer 83, goto zero in case 0
 * 3 and in case 2 87, goto yes 106, goto store from case 5 38 and case 6 34. The result pin stays too: without it
 * the answer and the result trade v0 and v1 (34 words differ). */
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
    switch (*question) {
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
        a = (*(unsigned long long *)&actor->flags & 0x1200000000ULL) == 0x200000000ULL;
        result = a;
        goto store;
    case 8:    /* it has an animation record whose clip is 0xe5 */
        a = 0;
        if (actor->anim)
            a = actor->anim->clip == CLIP_QUERIED;
        result = a;
    store:                      /* cases 5, 6 and 8 write the answer */
        q.answer = a;
        break;
    yes:                        /* case 3's value was 2 */
        result = 1;
    }
    *question = result;
}
