/* segment_query_set_field_60 0x1974f8: Stores field +0x60. */
#include "path.h"

void segment_query_set_field_60(SegmentQuery *query, int value)
{
    query->skip_type_102 = value;
}
