/* segment_query_set_ignore 0x1974e0: Stores the actor to ignore. */
#include "path.h"

void segment_query_set_ignore(SegmentQuery *query, void * value)
{
    query->ignore = (Actor *)value;
}
