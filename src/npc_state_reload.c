/* npc_state_reload 0x1357a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Reload state (verified: disassembly; roles inferred from the port's note): plays clip 57 (mode 2) unless it is playing; at the
 * clip's frame 5 sends the held gun (data +0x74) message 25 with the address of npc_alert_flag as its data; returns whether the
 * clip is done. */
#include "npc.h"

int npc_state_reload(Actor *actor)
{
    char *d = ACTOR_DATA(actor);

    if (actor->anim->clip != 57)
        actor_start_clip(actor, 57, 2);
    if (actor_clip_frame(actor) == 5)
        actor_send_message(*(Actor **)(d + 0x74), actor, MSG_SET_AMMO, (int)&npc_alert_flag, 0);
    return actor_clip_done(actor);
}
