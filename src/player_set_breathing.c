/* player_set_breathing 0x137078: Script action: sets the player's breath switch, interval and jitter, and picks the
 * update of the next breath (update_counter plus a random 0 to 2 * jitter, one more when that is 0).
 * Written this way to match: the four breath globals are written through one record pointer, as the original reaches
 * all four off one base register. */
#include "player.h"
#include "script_actions.h"
#include "screen.h"
#include "rand.h"

void player_set_breathing(int on, int interval, int jitter)
{
    BreathState *breath = (BreathState *)&breath_on;

    breath->on = on;
    breath->interval = interval;
    breath->jitter = jitter;
    breath->next = update_counter + rand_index(jitter * 2);
    if (breath->next == (int)update_counter)
        breath->next = breath->next + 1;
}
