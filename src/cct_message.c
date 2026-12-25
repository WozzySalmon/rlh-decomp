/* cct_message 0x100658: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since it is a switch
 * whose cases break to one return 1 after it, with the body order 0x29, 0x62, 0xc, 1).
 * Message 1 is ignored; 0xc replaces the menu words with the payload's nonzero
 * ones; 0x29 opens the terminal screen when the player is idle (state 1); 0x62
 * forgets the robot if the sender is it; the rest are the shared script
 * entity's. Returns 1 for those it handles. */
#include "cct.h"
#include "actor_kind.h"

int cct_message(Actor *actor, Actor *sender, int message, int *data, void *reply)
{
    CctData *d = CCT_DATA(actor);

    switch (message) {
    case 0x29:
        if (controlled_actor->kind == KIND_PLAYER && ACTOR_STATE(controlled_actor) == 1)
            cct_open(actor);
        break;
    case 0x62:
        if (d->robot == sender)
            d->robot = 0;
        break;
    case 0xc:
        if (data[6]) d->row_4 = data[6];
        if (data[5]) d->security_flag = data[5];
        if (data[4]) d->actor_decl = data[4];
        if (data[3]) d->ventilation_flag = data[3];
        break;
    case MSG_START:
        break;
    default:
        return scriptent_use_message(actor, (int)sender, message, data, reply);
    }
    return 1;
}
