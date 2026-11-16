/* player_fire_button_state 0x13b040: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the last two
 * returns written as `if (t != 0) return 1; else return 0;` make the compiler if-convert them into the `sltu` and
 * share one return with the first).
 * The dodge / fire countdown word: 2 while above 0, 1 when negative, 0 when idle. */
#include "player.h"

int player_fire_button_state(Player *unused)
{
    int t = player_dodge_timer;

    if (t > 0)
        return 2;
    if (t != 0)
        return 1;
    else
        return 0;
}
