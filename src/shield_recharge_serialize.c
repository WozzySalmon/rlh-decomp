/* shield_recharge_serialize 0x12fd78: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Saves or loads a shield recharger (verified: disassembly; roles inferred): the actor base through serialize_actor_base, then
 * its model id (Actor.model, +0xd4) through serialize_u32; when loading (mode bit 2) and the model is 721 (0x2d1, the used
 * state) it changes to that model again. Returns the bytes used. */
#include "gameplay.h"

int shield_recharge_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_actor_base(actor, buffer, mode);
    buffer += serialize_u32(&actor->model, buffer, mode);
    if ((mode & 2) && actor->model == 721)
        actor_change_model(actor, 721);
    return buffer - start;
}
