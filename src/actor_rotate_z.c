/* actor_rotate_z 0x125f40: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Rotates the actor's matrix (+0x60) in place about Z (the port's notes: inferred; the words: verified). */
#include "path.h"

void actor_rotate_z(Actor *actor, int angle)
{
    matrix_turn_z(ACTOR_MATRIX(actor), ACTOR_MATRIX(actor), angle);
}
