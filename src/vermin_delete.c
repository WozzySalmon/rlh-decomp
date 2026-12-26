/* vermin_delete 0x1424c8: On deleting an actor of type 0x3d, makes it explode: scale 7, damage 400 (inferred from the
 * constants; the type check is verified). */
#include "vermin.h"

void vermin_delete(Actor *vermin)
{
    if (vermin->type == 0x3d)
        vermin_explode(7.0f, vermin, 400);
}
