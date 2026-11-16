/* segment_query_init 0x197440: starts a search for actors along the segment from -> to, with every filter cleared.
 */
#include "path.h"

void segment_query_init(SegmentQuery *query, RwV3d *from, RwV3d *to)
{
    query->from = *from;
    query->done = 0;
    query->to = *to;
    segment_query_reset(query);
}
