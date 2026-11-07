/* npc_delete 0x131c98: a character is deleted: control goes back if it held it, its owner is told (message 0x62), and its voice is stopped. */
#include "npc.h"

void npc_delete(Actor *actor)
{
    Npc *npc = (Npc *)actor;

    if (actor == controlled_actor)
        actor_give_control(actor, 0);
    if (actor->owner != 0)
        actor_send_message(actor->owner, actor, 0x62, 0, 0);
    actor_sound_stop(npc->voice, 0.4f);
    npc->voice = -1;
}
