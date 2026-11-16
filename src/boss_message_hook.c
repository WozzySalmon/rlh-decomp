/* boss_message_hook 0x10f178: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Message hook shared by the BFG boss (stage unused); Creature.boss_phase is
 * reached through the data block at +0x168 (+0xf0). Message 10 (a hit):
 * nothing in phase 24 (returns 1); with no shield actor (boss_shield) 0;
 * otherwise asks the shield message 114 and, only if its answer is 0,
 * forwards the hit to it and returns 1 (verified). Message 0x47 with
 * sub-code 0x11 in the data's word 3 clears the phase and returns 1. Message
 * 111 stores the shield actor in the data and returns 1. Message 114 with
 * data word 0 = 3 stores whether the phase is 0x25, with 8 whether it is 24
 * or 25, returns 1; else 0 (verified). The shield's answer is loaded into
 * $2, as the original loads it: without the block's register variable this
 * compiler gives that load $3 (it writes no instruction; see the results). */
#include "creature_update.h"

OWN(0x40f5b8, Actor *boss_shield);

int boss_message_hook(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply)
{
    char *block = ACTOR_DATA(creature);
    int answer;

    switch (message) {
    case MSG_CHANGE_STATE:
        if (((int *)data)[3] != 0x11)
            return 0;
        *(int *)(block + 0xf0) = 0;
        break;
    case MSG_HIT:
        if (*(int *)(block + 0xf0) == 24)
            break;
        if (!boss_shield)
            return 0;
        answer = 0;
        actor_send_message(boss_shield, (Actor *)creature, MSG_QUERY_STATE, (int)&answer, 0);
        {
            register int replied asm("$2");

            replied = answer;
            if (replied)
                return 0;
        }
        actor_send_message(boss_shield, sender, MSG_HIT, (int)data, reply);
        break;
    case MSG_QUERY_STATE:
        switch (*(int *)data) {
        case 8:
            *(int *)data = *(unsigned int *)(block + 0xf0) - 24 < 2;
            break;
        case 3:
            *(int *)data = *(int *)(block + 0xf0) == 0x25;
            break;
        default:
            return 0;
        }
        break;
    case MSG_SHIELD:
        *(Actor **)data = boss_shield;
        break;
    default:
        return 0;
    }
    return 1;
}
