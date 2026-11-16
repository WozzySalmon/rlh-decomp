/* get_follow_distance 0x19a7a8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own
 * gp-relative globals declared OWN (own_fix.py)).
 * Reads back the four stored follow distances (verified). */
#include "npc.h"
OWN(0x410168, float follow_move_on_distance);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x41016c, float follow_stand_distance);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x410170, float follow_run_distance);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x410174, float follow_walk_distance);   /* reached gp-relative in the original (own_fix.py) */

void get_follow_distance(float *a, float *b, float *c, float *d)
{
    *a = follow_move_on_distance;
    *b = follow_stand_distance;
    *c = follow_run_distance;
    *d = follow_walk_distance;
}
