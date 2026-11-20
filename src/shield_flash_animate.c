/* shield_flash_animate 0x1b9b80: byte for byte the original's (match_check.py: MATCH, 2026-11-18, since every
 * access
 * is written as shield_effects[i].field, the flash slots as the record's own slots[j] array (shield.h), and the atomic
 * as a pointer field: the original recomputes i * 364 at each use and keeps one copy of the slot's address per
 * access, which this form gives).
 * Advances the flash animation of the shield effects in use: for each effect, each of its flashes whose timer is
 * below its duration (c) has its pair interpolated by the elapsed fraction, from the slot's two start values (a, b)
 * to 1.038 and 0; a flash whose timer has reached its duration is deactivated. The effect is marked active again
 * while at least one flash animates, cleared at the top, and its atomic is then drawn through the flash overlay
 * (verified: disassembly; the roles of a, b and c are open, shield.h). */
#include "shield.h"
#include "overlay.h"

void shield_flash_animate(void)
{
    float ratio;
    int i;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        if (shield_effects[i].active) {
            shield_effects[i].active = 0;
            for (j = 0; j < shield_effects[i].flash_count; j++) {
                if (shield_effects[i].slots[j].timer < shield_effects[i].slots[j].c) {
                    ratio = shield_effects[i].slots[j].timer / shield_effects[i].slots[j].c;
                    shield_effects[i].active = 1;
                    shield_effects[i].hit_points[j].scale =
                        (1.0f - ratio) * shield_effects[i].slots[j].a + ratio * 1.038f;
                    shield_effects[i].hit_points[j].alpha =
                        (1.0f - ratio) * shield_effects[i].slots[j].b + ratio * 0.0f;
                } else {
                    shield_effects[i].slots[j].active = 0;
                }
            }
            overlay_atomic_render((RpAtomic *)shield_effects[i].atomic, (OverlayFlashes *)&shield_effects[i]);
        }
    }
}
