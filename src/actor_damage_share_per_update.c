/* actor_damage_share_per_update 0x192df0: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * The part of `amount` dealt in
 * this update when it is spread over 30 updates by the update counter
 * (verified). */
#include "actor.h"
#include "screen.h"

int actor_damage_share_per_update(int amount)
{
    int n = update_counter % 30u;

    if (n > 0) {
        float before = (float)(n - 1) * FRAME_TIME * (float)amount;
        float upto = (float)n * FRAME_TIME * (float)amount;
        return (int)(upto - (float)(int)before);
    }
    return (int)((float)amount * FRAME_TIME);
}
