/* get_follow_distance 0x19a7a8: reads back the four stored follow distances (verified). */
#include "npc.h"

void get_follow_distance(float *a, float *b, float *c, float *d)
{
    *a = follow_move_on_distance;
    *b = follow_stand_distance;
    *c = follow_run_distance;
    *d = follow_walk_distance;
}
