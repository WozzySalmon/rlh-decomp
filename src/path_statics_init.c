/* path_statics_init 0x198f68: Static constructor of an array of 8 objects whose constructor was emptied: only the
 * counting loop is left (inferred from the port's note; the loop is verified from the words). */
#include "path.h"

void path_statics_init(void)
{
    int i;

    for (i = 7; i != -1; i--)
        ;
}
