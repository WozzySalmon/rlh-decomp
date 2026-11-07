/* muzzle_light_template 0x145280: fills the static record at 0x412e80 for
 * a muzzle light: type 0x55, -1 in the words the others use as "none", the
 * given word 8 and two floats, the rest cleared. */
#include "weapon.h"

void muzzle_light_template(int word8, float word10, float word12)
{
    MuzzleLightRecord *r = &muzzle_light_record;

    r->word42 = -1;
    r->word0 = 0;
    r->kind = 0x55;
    r->word7 = 3;
    r->word8 = word8;
    r->word10 = word10;
    r->word12 = word12;
    r->word5 = 0;
    r->word6 = 0;
    r->word13 = 0;
    r->word14 = 0;
    r->word16 = 0;
    r->word17 = 0;
    r->word18 = 0;
    r->word19 = 0;
    r->word20 = 0;
    r->word1 = -1;
    r->word47 = 0;
    r->word48 = 0;
    r->word43 = -1;
    r->word44 = -1;
    r->word45 = -1;
}
