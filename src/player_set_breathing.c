/* player_set_breathing 0x137078: script action: sets the player's breath switch, interval and jitter, and picks the update of the next breath (update_counter plus a random 0 to 2 * jitter, one more when that is 0). */
#include "player.h"
#include "script_actions.h"
#include "screen.h"
#include "rand.h"

void player_set_breathing(int on, int interval, int jitter)
{
    breath_on = on;
    breath_interval = interval;
    breath_jitter = jitter;
    breath_next = update_counter + rand_index(jitter * 2);
    if (breath_next == (int)update_counter)
        breath_next = breath_next + 1;
}
