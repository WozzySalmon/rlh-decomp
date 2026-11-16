/* path_route 0x1cb520: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two pointer
 * tests are separate ifs that each return 0).
 * The next node on a route from one path node to
 * another, via path_find_route; 0 if either is missing (verified). */
#include "path.h"

PathNode *path_route(Actor *actor, PathNode *from, PathNode *to, unsigned int flags, int want_distance)
{
    float distance = 0.0f;

    if (!from)
        goto none;
    if (!to)
        goto none;
    return path_find_route(actor, from, to, flags, want_distance, &distance);
none:
    return 0;
}
