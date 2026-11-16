/* shield_recharge_message 0x12ffb0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * A shield recharger's messages (verified: disassembly; roles inferred from the port's note). Message 10 (damage; data is
 * {u16 amount, ..., int type at +4}): when its charge (the 16-bit hit points, actor +0x26c) is above 1 and the damage type
 * counts (shield_type_counts), lowers the charge by the amount; at 0 or below it is set to 1 and, if data +0x14 names
 * a model, the actor changes to it and sets flag 0x80000. Message 0x72 with *data == 0 answers *data = (charge < 2), i.e.
 * used up. Both answer 1; anything else 0. */
#include "gameplay.h"

int shield_recharge_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    char *d = ACTOR_DATA(actor);
    unsigned short *hp = (unsigned short *)((char *)actor + 0x26c);
    unsigned short *hit = (unsigned short *)data;

    switch (message) {
    case MSG_HIT:
        if (*(short *)hp >= 2 && shield_type_counts(*(int *)(hit + 2))) {
            *hp = *hp - hit[0];
            if ((short)*hp <= 0) {
                *hp = 1;
                if (*(int *)(d + 0x14)) {
                    actor_change_model(actor, *(int *)(d + 0x14));
                    actor->flags |= 0x80000;
                }
            }
        }
        break;
    case MSG_QUERY_STATE:
        if (*(int *)data != 0)
            return 0;
        *(int *)data = *(short *)hp < 2;
        break;
    default:
        return 0;
    }
    return 1;
}
