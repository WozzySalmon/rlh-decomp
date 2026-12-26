/* segment_query_set_field_44 0x1974f0: Stores the excluded categories. */
#include "path.h"

void segment_query_set_field_44(SegmentQuery *query, unsigned int value)
{
    query->excluded = value;
}
