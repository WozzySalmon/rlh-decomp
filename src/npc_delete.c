/* npc_delete 0x131c98: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the voice handle is
 * read off the kind's data base (ACTOR_DATA, +0xc0) taken after the two message calls).
 * A character is deleted: control goes back if it held it, its owner is told (message 0x62), and its voice is
 * stopped. */
#include "npc.h"

void npc_delete(Actor *actor)
{
    char *d;

    if (actor == controlled_actor)
        actor_give_control(actor, 0);
    if (actor->owner != 0)
        actor_send_message(actor->owner, actor, 0x62, 0, 0);
    d = ACTOR_DATA(actor); /* the voice handle is at data +0xc0 (actor +0x228) */
    actor_sound_stop(*(int *)(d + 0xc0), 0.4f);
    *(int *)(d + 0xc0) = -1;
}
