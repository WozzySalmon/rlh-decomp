/* armor_charger_message 0x12fa00: message 0x29 (use) asks the controlled
 * actor for armour (message 0x8e, up to the charger's remaining charge at
 * +0x1a4), takes what was given from the charge and, when it reaches 0,
 * changes the model and sets state 2. Any other message goes to
 * scriptent_use_message. */
#include "gameplay.h"

int armor_charger_message(Actor *actor, int a1, int message, void *data, void *data2)
{
    int *d = (int *)((char *)actor + 0x168);
    int *charge = d + 0x3c / 4;   /* remaining charge (inferred) */
    int given = 0;

    if (message != 0x29)
        return scriptent_use_message(actor, a1, message, data, data2);
    __asm__("" : "+r"(d));   /* keeps d in a saved register across the call, as the original does (its frame size) */
    actor_send_message(controlled_actor, actor, 0x8e, *charge, &given);
    if (given != 0) {
        *charge -= given;
        if (*charge == 0) {
            actor_change_model(actor, d[0x38 / 4]);
            ACTOR_STATE(actor) = 2;
        }
    }
    return 1;
}
