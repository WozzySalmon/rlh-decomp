/* player_fire_button_state 0x13b040: the dodge / fire countdown word: 2 while above 0, 1 when negative, 0 when idle. */
#include "player.h"

int player_fire_button_state(void)
{
    int t = player_dodge_timer;

    if (t > 0)
        return 2;
    return t != 0;
}
