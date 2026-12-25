/* muzzle_light_template 0x145280: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since word0
 * (+0x00, the pointer field) is stored through a pointer type: its own alias set keeps the -1 store at +0xb4 and
 * the li 3 of flags in the original's order (before the alias-set split sched2 emitted sw a3,180 one slot above
 * addiu a2,zero,3, 2 words off)).
 * Fills the static record at 0x412e80 for
 * a muzzle light: type 0x55, -1 in the words the others use as "none", the
 * given word 8 and two floats, the rest cleared. */
#include "weapon.h"

void muzzle_light_template(int word8, float word10, float word12)
{
    MuzzleLightRecord *r = &muzzle_light_record;

    /* word0 (+0x00) is a pointer field, set to NULL; verified: written as a
     * pointer store it has its own alias set, so the scheduler keeps the -1
     * store at +0xb4 behind the `li 3` of flags, as the original has them. */
    *(void **)&r->word0 = 0;
    r->kind = 0x55;
    r->flags = 3;
    r->colour = word8;
    r->intensity = word10;
    r->radius = word12;
    r->word5 = 0;
    r->word6 = 0;
    r->word13 = 0;
    r->word14 = 0;
    r->word16 = 0;
    r->word17 = 0;
    r->word18 = 0;
    r->word19 = 0;
    r->word20 = 0;
    r->section = -1;
    r->word47 = 0;
    r->word48 = 0;
    r->word42 = -1;
    r->word43 = -1;
    r->word44 = -1;
    r->word45 = -1;
}
