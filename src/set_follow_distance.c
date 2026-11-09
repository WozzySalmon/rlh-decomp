/* set_follow_distance 0x19a790: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores four follow distances (script action) into this file's own gp-relative floats
 * (verified; roles are npc.h's follow_* comments). */
#include "script_actions.h"

OWN(0x410168, float follow_move_on_distance);
OWN(0x41016c, float follow_stand_distance);
OWN(0x410170, float follow_run_distance);
OWN(0x410174, float follow_walk_distance);

void set_follow_distance(float a, float b, float c, float d)
{
    follow_move_on_distance = a;
    follow_stand_distance = b;
    follow_run_distance = c;
    follow_walk_distance = d;
}
