/* script_level_leave_effects 0x1c7450: One last update of the sparks and the effect emitters when a level is left. */
#include "level.h"
#include "fx.h"


void script_level_leave_effects(void)
{
    sparks_update();
    fx_emitters_update();
}
