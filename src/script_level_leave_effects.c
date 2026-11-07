/* script_level_leave_effects 0x1c7450: one last update of the sparks and the effect emitters when a level is left. */
#include "level.h"

void sparks_update(void);        /* 0x1c4df0 */
void fx_emitters_update(void);   /* 0x1bd6a0 */

void script_level_leave_effects(void)
{
    sparks_update();
    fx_emitters_update();
}
