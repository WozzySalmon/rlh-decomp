/* assign_vo_fire 0x100548: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Fires an assign-voice-over entity: looks up the actor whose declaration
 * index is in its data (+0x1a0); if there is one, sends it message 0x50 (80) with the three values (+0x1a4 to
 * +0x1ac) as a 12-byte payload (stack words 3 to 5 of a 24-byte block) and the entity as sender, and logs
 * "Assigning VO for %d to %d, %d, %d" (verified: disassembly; the message's role is inferred). */
#include "scriptent.h"
#include "system.h"

void assign_vo_fire(Actor *actor)
{
    AssignVoData *d = (AssignVoData *)ACTOR_DATA(actor);
    Actor *target = actor_by_decl_index(d->target_decl);
    int payload[6];

    if (target) {
        payload[3] = d->values[0];
        payload[4] = d->values[1];
        payload[5] = d->values[2];
        actor_send_message(target, actor, 80, (int)payload, 0);
        debug_printf("Assigning VO for %d to %d, %d, %d.\n", d->target_decl, d->values[0], d->values[1], d->values[2]);
    }
}
