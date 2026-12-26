/* gamestate00_cb3 0x169b70: Game state 0's callback: pops the screen stack back to the game (verified). */
#include "screen.h"

void gamestate00_cb3(void)
{
    screen_pop_to_game();
}
