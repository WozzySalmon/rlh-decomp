/* loading_statics_init 0x1b6538: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Static constructor for a 31 x 30 array of objects whose constructor was emptied: only the
 * counting loops are left (inferred from the disassembly; the array and its type are open). */
#include "level_data.h"

void loading_statics_init(void)
{
    int i, j;

    for (i = 31; i != -1; i--)
        for (j = 29; j != -1; j--)
            ;
}
