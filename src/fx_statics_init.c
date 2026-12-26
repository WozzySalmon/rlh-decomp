/* fx_statics_init 0x1c7568: Static constructor of an array of 10 objects whose constructor was emptied: only the
 * counting loop is left (inferred from the port's note; the loop is verified from the words). */
#include "fx.h"

void fx_statics_init(void)
{
    int i;

    for (i = 9; i != -1; i--)
        ;
}
