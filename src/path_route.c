/* path_route 0x1cb520: the next node on a route from one path node to
 * another, via path_find_route; 0 if either is missing (verified). */
#include "path.h"

PathNode *path_route(Actor *actor, PathNode *from, PathNode *to, unsigned int flags, int want_distance)
{
    float distance = 0.0f;

    if (!from || !to)
        return 0;
    return path_find_route(actor, from, to, flags, want_distance, &distance);
}
