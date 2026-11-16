/* vermin_update 0x1425a0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * On a vermin's first frame (flags bit 2; role inferred), switches to its model group when one is set. */
#include "vermin.h"

void vermin_update(Actor *vermin)
{
    Vermin *v = (Vermin *)vermin;

    if ((vermin->flags & 2) && v->model_swap)
        actor_change_model(vermin, v->model_swap);
}
