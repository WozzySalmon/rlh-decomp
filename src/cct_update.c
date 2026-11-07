/* cct_update 0x100740: the shared script entity update. */
#include "cct.h"

void cct_update(Actor *actor)
{
    scriptent_update_common(actor);
}
