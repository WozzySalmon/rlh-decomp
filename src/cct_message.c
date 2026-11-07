/* cct_message 0x100658: message 1 is ignored; 0xc replaces the menu words with the payload's nonzero ones;
 * 0x29 opens the terminal screen when the player is idle (state 1); 0x62 forgets the robot if the sender is
 * it; the rest are the shared script entity's. Returns 1 for those it handles. */
#include "cct.h"

int cct_message(Actor *actor, Actor *sender, int message, int *data, void *reply)
{
    CctData *d = CCT_DATA(actor);
    Actor *player;

    if (message == 0xc) {
        if (data[6]) d->row_4 = data[6];
        if (data[5]) d->flag_b = data[5];
        if (data[4]) d->actor_decl = data[4];
        if (data[3]) d->flag_a = data[3];
        return 1;
    }
    if (message == 1)
        return 1;
    if (message == 0x29) {
        player = controlled_actor;
        if (player->kind == 5 && ACTOR_STATE(player) == 1)
            cct_open(actor);
        return 1;
    }
    if (message == 0x62) {
        if (d->robot == sender)
            d->robot = 0;
        return 1;
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
