/* list_statics_init 0x17b130: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The static constructor of an array of 25 objects whose constructor was emptied: only the counting loop is left
 * (inferred from the port's note; the loop is verified from the words). */
#include "message_box.h"

void list_statics_init(void)
{
    int i;

    for (i = 24; i != -1; i--)
        ;
}
