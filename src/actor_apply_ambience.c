/* actor_apply_ambience 0x18eb08: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Gives the actor the ambience volume that lights it: ambience_for_actor fills
 * the record (colour, intensity, radius) and only its colour and intensity go
 * on to ambience_set_current. The record is a room ambient's shape, the same
 * one ambience_for_actor takes (verified: the two calls and the two words read
 * between them, from the disassembly). */
#include "light.h"

void actor_apply_ambience(Actor *actor)
{
    RoomAmbient ambient;

    ambience_for_actor(actor, &ambient);
    ambience_set_current(ambient.colour, ambient.intensity);
}
