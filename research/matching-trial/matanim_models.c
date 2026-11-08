/* matanim_models 0x151240: matching trial (MATCH, 2026-11-08). Resets the ambient colour to white and loads material animation section 31 (the models section). */
#include "light.h"
#include "matanim.h"

void matanim_models(void)
{
    set_ambient_colour(0, 1.0f, 1.0f, 1.0f);
    matanim_section(31);
}
