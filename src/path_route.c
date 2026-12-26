/* path_route 0x1cb520: The next node on a route from one path node to another, via path_find_route. Returns 0 if
 * either is missing (verified).
 * Written this way to match: both missing-node tests are one `from != 0 && to != 0` guard over a single return 0. */
#include "path.h"

PathNode *path_route(Actor *actor, PathNode *from, PathNode *to, unsigned int flags, int want_distance)
{
    float distance = 0.0f;

    if (from != 0 && to != 0)
        return path_find_route(actor, from, to, flags, want_distance, &distance);
    return 0;
}
