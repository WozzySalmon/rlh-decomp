/* player_set_breathing 0x137078: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the four
 * breath globals are written through one record pointer, as the original reaches all four off one base register).
 * Script action: sets the player's breath switch, interval and jitter, and picks the update of the next breath
 * (update_counter plus a random 0 to 2 * jitter, one more when that is 0). */
#include "player.h"
#include "script_actions.h"
#include "screen.h"
#include "rand.h"

/* The four breath globals (breath_on to breath_next, header: player.h) are consecutive words at 0x2b85c0 and the original
 * reaches all four off one base register (one address built, then 4(s0), 8(s0), 12(s0)): they are one record in its
 * source (inferred from the words). The file's cast of &breath_on to that record gives the same code; the header keeps
 * the four names. */
typedef struct BreathState {
    int on;       /* breath_on */
    int interval; /* breath_interval */
    int jitter;   /* breath_jitter */
    int next;     /* breath_next */
} BreathState;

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
