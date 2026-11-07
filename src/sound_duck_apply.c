/* sound_duck_apply 0x156008: a sound of group `slot` starts: every other
 * group n named in its rule's duck_mask gets duck += duck_amount, and its
 * sounds' volume is set to max(duck_limit, duck) + 6 over duck_ramp/30 s
 * (verified from the disassembly; the names are inferred). */
#include "sound.h"

void sound_duck_apply(int slot)
{
    SoundGroupRule *rules, *rule;
    ActiveSound *s;
    int g;

    if (sound_bank == 0)
        return;
    rules = sound_bank->rules;
    rule = &rules[slot];
    if (rule->duck_mask == 0)
        return;
    if (rule->duck_amount == 0)
        return;
    for (g = 0; g < 32; g++) {
        int duck, ramp;

        if (!((rule->duck_mask >> g) & 1) || g == slot)
            continue;
        duck = sound_groups[g].duck + rule->duck_amount;
        sound_groups[g].duck = duck;
        ramp = (rules[g].duck_ramp * 1000) / 30;
        if (rules[g].duck_limit > duck)
            duck = rules[g].duck_limit;
        for (s = sound_groups[g].head; s; s = s->next)
            sound_handle_set_volume(s->handle, duck + 6, ramp);
    }
}
