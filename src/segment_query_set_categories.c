/* segment_query_set_categories 0x1974d8: Stores the categories an actor must share. */
#include "path.h"

void segment_query_set_categories(SegmentQuery *query, int value)
{
    query->categories = value;
}
