/* actor_query_state 0x18fa28: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the answer is
 * its own local (v0) and the result is pinned to v1, the shared tails are labels reached by goto (one/answer,
 * compare, zero, store, yes), message 0x39's value is read into a local before the shared compare, and flags with
 * flags2 are read as one 64-bit word).
 * Answers a numbered state question about an
 * actor and writes the answer over the number (message 0x39's value tests,
 * message 0x5a, attacked-by kinds 7, 6, 5, a flag test, a clip test; the
 * roles of the numbers are inferred, the logic verified). */
#include "actor_update.h"

#define MESSAGE_VALUE 0x39
#define MESSAGE_STATE 0x5a
/* The labels are the original's shared tails: `one` and `answer` (cases 0 and 2), `compare` (cases 1 and 3),
 * `zero`, `store` and `yes`. */
#define CLIP_QUERIED 0xe5   /* the animation clip question 8 asks for (verified) */

void actor_query_state(Actor *actor, int *question)
{
    struct { float value; int answer; } q;
    int a;          /* the answer written to q.answer */
    float value;    /* message 0x39's value, read before the shared compare */
    register int result asm("$3");   /* nudge: the original keeps the result in v1 (it never lives across a call) */
    float threshold;

    q.answer = 0;
    q.value = 0.0f;
    switch (*question) {
    case 0:    /* dead or deleted */
        q.answer = 0;
        if (ACTOR_HEALTH(actor) <= 0)
            goto one;
        if (actor->flags & 1) {
            a = 1;
            result = 1;
            goto answer;
        }
        goto zero;
    case 1:    /* message 0x39's value is 0 */
        actor_send_message(actor, 0, MESSAGE_VALUE, (int)&q, 0);
        value = q.value;
        a = 1;
        threshold = 0.0f;
        goto compare;
    case 2:    /* it is at least 1 and under 2 */
        actor_send_message(actor, 0, MESSAGE_VALUE, (int)&q, 0);
        q.answer = 0;
        if (!(q.value >= 1.0f))
            goto zero;
        if (q.value < 2.0f) {
        one:
            a = 1;
            result = 1;
        answer:
            q.answer = a;
            break;
        }
        result = 0;
        break;
    case 3:    /* it is 2 */
        actor_send_message(actor, 0, MESSAGE_VALUE, (int)&q, 0);
        value = q.value;
        a = 1;
        threshold = 2.0f;
    compare:
        q.answer = a;
        if (value == threshold)
            goto yes;
        q.answer = 0;
    default:
    zero:
        result = 0;
        break;
    case 4:    /* message 0x5a answers */
        actor_send_message(actor, 0, MESSAGE_STATE, (int)&q.answer, 0);
    case 7:
        result = q.answer;
        break;
    case 5:    /* attacked by a kind 7, 6 or 5 actor (the first to answer) */
        a = persist_slot_query(actor, 7);
        q.answer = a;
        result = a;
        if (result)
            break;
        a = persist_slot_query(actor, 6);
        q.answer = a;
        result = a;
        if (result)
            break;
        a = persist_slot_query(actor, 5);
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
    store:
        q.answer = a;
        break;
    yes:
        result = 1;
    }
    *question = result;
}
