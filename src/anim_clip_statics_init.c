/* anim_clip_statics_init 0x19dee0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * static constructor of an array of 600 objects whose constructor was emptied: only the counting loop is left
 * (inferred from the port's note; the loop is verified from the words). */
#include "anim.h"

void anim_clip_statics_init(void)
{
    int i;

    for (i = 599; i != -1; i--)
        ;
}
