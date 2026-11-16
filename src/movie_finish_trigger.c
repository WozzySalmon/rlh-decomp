/* movie_finish_trigger 0x170980: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A movie has ended: fades the screen in (screen_fade 0.0) and sets the movie's output trigger. The export range
 * also holds an unrelated routine at 0x1709b0 that nothing calls directly (bounded-list push; not written). */
#include "timer.h"
#include "screen.h"
#include "trigger.h"

void movie_finish_trigger(int trigger)
{
    screen_fade(0.0f);
    trigger_set(trigger, 1);
}
