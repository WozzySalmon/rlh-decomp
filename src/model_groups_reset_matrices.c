/* model_groups_reset_matrices 0x1c2be0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the frame matrix (record +0x80) of each of the 774 model records, counted down from 773 while the pointer walks up from the first, to the identity (verified from the words). Its only reference is the static-initialiser table (cxx_static_init_register_object), so it is a static constructor (inferred). */
#include "anim.h"
#include "maths.h"

void model_groups_reset_matrices(void)
{
    ModelRecord *record = model_records;
    int i;

    for (i = 773; i != -1; i--, record++)
        matrix_identity((RwMatrix *)record->frame);
}
