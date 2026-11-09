/* actor_play_and_turn 0x198d20: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Starts the clip (mode 2) unless it is the one playing, then turns the actor about Y by the negated rate degrees
 * (rate x 2048 / 360 steps; verified). The header declares actor_rotate_y void, so the tail call has no return. */
#include "npc.h"
#include "player.h"

int actor_play_and_turn(Actor *actor, int clip, float rate)
{
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 2);
    actor_rotate_y(actor, (int)(-rate * 2048.0f / 360.0f));
}
