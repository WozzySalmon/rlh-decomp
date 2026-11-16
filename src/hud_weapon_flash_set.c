/* hud_weapon_flash_set 0x169ff8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * For each of the ten colour entries of the HUD object's menu model: with `on` the entry's
 * current value is cleared and its fade_to takes fade_from; without, fade_to is cleared and current takes fade_from; then the entry's
 * alpha (its per-update step) is fade_from / steps, a division the game traps on zero (verified from the words; roles inferred). */
#include "hud.h"

void hud_weapon_flash_set(int index, int on, unsigned char steps)
{
    MenuModel *object = hud_object(index);
    int cursor = (int)object;       /* the game's loop steps an integer address (signed compare) */
    int end = cursor + 80;
    MenuModel *p;

    do {
        p = (MenuModel *)cursor;    /* entry i is read as entry 0 of the model shifted by 8 i bytes */
        if (on) {
            p->colours[0].current = 0;
            p->colours[0].fade_to = p->colours[0].fade_from;
        } else {
            p->colours[0].fade_to = 0;
            p->colours[0].current = p->colours[0].fade_from;
        }
        p->colours[0].alpha = (unsigned int)p->colours[0].fade_from / steps;
        cursor += 8;
    } while (cursor < end);
}
