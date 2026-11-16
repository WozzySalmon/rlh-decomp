/* actor_send_in_radius 0x18ff98: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * send_in_radius with no cone. */
#include "actor_update.h"

int actor_send_in_radius(Actor *source, int message, int data, void *reply, float radius)
{
    return send_in_radius(source, message, data, 0, reply, radius);
}
