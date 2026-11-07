/* segment_query_reset 0x1974a8: clears a segment search's filters, mode, current actor and +0x60/+0x64 fields. */
#include "path.h"

void segment_query_reset(SegmentQuery *query)
{
    query->mode = 0;
    *(int *)&query->unknown_30[0] = 0;
    *(int *)&query->unknown_30[4] = 0;
    *(int *)&query->unknown_30[8] = 0;
    *(int *)&query->unknown_30[12] = 0;
    query->categories = 0;
    query->excluded = 0;
    query->current = 0;
    query->field_60 = 0;
    query->ignore = 0;
}
