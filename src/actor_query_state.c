/* actor_query_state 0x18fa28: answers a numbered state question about an
 * actor and writes the answer over the number (message 0x39's value tests,
 * message 0x5a, attacked-by kinds 7, 6, 5, a flag test, a clip test; the
 * roles of the numbers are inferred, the logic verified). */
#include "actor_update.h"

#define MESSAGE_VALUE 0x39
#define MESSAGE_STATE 0x5a
#define CLIP_QUERIED 0xe5   /* the animation clip question 8 asks for (verified) */

void actor_query_state(Actor *actor, int *question)
{
    struct { float value; int answer; } q;
    int result;

    q.value = 0.0f;
    q.answer = 0;
    result = 0;
    switch (*question) {
    case 0:    /* dead or deleted */
        q.answer = 0;
        if (ACTOR_HEALTH(actor) <= 0) {
            q.answer = 1;
            result = 1;
        } else if (actor->flags & 1) {
            q.answer = 1;
            result = 1;
        }
        break;
    case 1:    /* message 0x39's value is 0 */
        actor_send_message(actor, 0, MESSAGE_VALUE, (int)&q, 0);
        q.answer = q.value == 0.0f;
        result = q.answer;
        break;
    case 2:    /* it is at least 1 and under 2 */
        actor_send_message(actor, 0, MESSAGE_VALUE, (int)&q, 0);
        q.answer = 0;
        if (q.value >= 1.0f) {
            if (q.value < 2.0f) {
                q.answer = 1;
                result = 1;
            }
        }
        break;
    case 3:    /* it is 2 */
        actor_send_message(actor, 0, MESSAGE_VALUE, (int)&q, 0);
        q.answer = q.value == 2.0f;
        result = q.answer;
        break;
    case 4:    /* message 0x5a answers */
        actor_send_message(actor, 0, MESSAGE_STATE, (int)&q.answer, 0);
        result = q.answer;
        break;
    case 5:    /* attacked by a kind 7, 6 or 5 actor (the first to answer) */
        q.answer = persist_slot_query(actor, 7);
        result = q.answer;
        if (!result) {
            q.answer = persist_slot_query(actor, 6);
            result = q.answer;
            if (!result) {
                q.answer = persist_slot_query(actor, 5);
                result = q.answer;
            }
        }
        break;
    case 6:    /* flags2 has bit 2 and not bit 0x10 */
        q.answer = (actor->flags2 & 0x12) == 0x2;
        result = q.answer;
        break;
    case 7:
        result = q.answer;
        break;
    case 8:    /* it has an animation record whose clip is 0xe5 */
        result = 0;
        if (actor->anim)
            result = actor->anim->clip == CLIP_QUERIED;
        q.answer = result;
        break;
    default:
        break;
    }
    *question = result;
}
