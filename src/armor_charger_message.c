/* armor_charger_message 0x12fa00: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the +0x168 base
 * is computed before the message test and the charge and model are read through it (lw a3,60(s0), lw a1,56(s0)),
 * with given = 0 assigned inside the arm).
 * Message 0x29 (use) asks the controlled actor for armour (message 0x8e, up to
 * the charger's remaining charge at +0x1a4), takes what was given from the charge
 * and, when it reaches 0, changes the model and sets state 2. Any other message
 * goes to scriptent_use_message. */
#include "gameplay.h"

int armor_charger_message(Actor *actor, int a1, int message, void *data, void *data2)
{
    int *d = (int *)ACTOR_DATA(actor);   /* the kind's own record at +0x168: the original's addiu s0,actor,360 */
    int given;

    if (message == 0x29) {
        given = 0;
        actor_send_message(controlled_actor, actor, 0x8e, d[0x3c / 4], &given);   /* +0x1a4 remaining charge (inferred) */
        if (given != 0) {
            d[0x3c / 4] -= given;
            if (d[0x3c / 4] == 0) {
                actor_change_model(actor, d[0x38 / 4]);   /* +0x1a0 the model (inferred) */
                ACTOR_STATE(actor) = 2;
            }
        }
        return 1;
    }
    return scriptent_use_message(actor, a1, message, data, data2);
}
