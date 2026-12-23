/* muzzle_light_template 0x145280: fills the static record at 0x412e80 for
 * a muzzle light: type 0x55, -1 in the words the others use as "none", the
 * given word 8 and two floats, the rest cleared. */
#include "weapon.h"

void muzzle_light_template(int word8, float word10, float word12)
{
  MuzzleLightRecord *r = &muzzle_light_record;
  MuzzleLightRecord *new_var;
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
  (new_var = r)->word18 = 0;
  new_var->word19 = 0;
  new_var->word20 = 0;
  new_var->word1 = -1;
  new_var->word47 = 0;
  new_var->word48 = 0;
  new_var->word42 = -1;
  new_var->word43 = -1;
  new_var->word44 = -1;
  new_var->word45 = -1;
}
