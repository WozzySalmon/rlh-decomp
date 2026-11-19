/* matrix_copy_rows 0x1cfd90: a frame's matrix (RwFrame's modelling matrix, at +0x10) as a packed 4x4 of floats,
 * through matrix_to_4x4: a jump into it, as the original's two words are (verified from the words). */
#include "maths.h"
#include "player.h"

void matrix_copy_rows(void *frame, float *out)
{
    matrix_to_4x4((RwMatrix *)((char *)frame + 0x10), out);
}
