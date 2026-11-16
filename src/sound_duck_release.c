/* sound_duck_release 0x156150: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the mask shift is
 * a signed one, as the original's srav).
 * A sound of group `slot` ends: the reverse of
 * sound_duck_apply: duck -= duck_amount, and the other groups' sounds get
 * volume min(duck, 0) + 6 over release_ramp/30 s (verified). */
#include "sound.h"

void sound_duck_release(int slot)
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
        int duck, level, ramp;

        if (!(((int)rule->duck_mask >> g) & 1) || g == slot)   /* signed shift, as the original's srav (verified) */
            continue;
        duck = sound_groups[g].duck - rule->duck_amount;
        sound_groups[g].duck = duck;
        level = duck <= 0 ? duck : 0;
        ramp = (rules[g].release_ramp * 1000) / 30;
        for (s = sound_groups[g].head; s; s = s->next)
            sound_handle_set_volume(s->handle, level + 6, ramp);
    }
}
