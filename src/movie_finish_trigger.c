/* movie_finish_trigger 0x170980: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A movie has ended: fades the screen in (screen_fade 0.0) and sets the movie's output trigger. The export range
 * also holds model_nth_atomic_cb (0x1709b0), written below. */
#include "timer.h"
#include "screen.h"
#include "trigger.h"
#include "model.h"
#include "renderware.h"

void movie_finish_trigger(int trigger)
{
    screen_fade(0.0f);
    trigger_set(trigger, 1);
}

/* model_nth_atomic_cb 0x1709b0 (no export entry: the export folds it into movie_finish_trigger's range, so it is
 * written here, right after it, and compared as part of it). RpClumpForAllAtomics callback for model_atomic_at:
 * search is {N, count so far, result}. A rendered atomic with geometry (flag 4) is stored in search[2] when the
 * count has reached N, which stops the walk (returns 0); otherwise it is counted. The counted path has its own
 * return, as the original's has (verified from the words). */
void *model_nth_atomic_cb(void *atomic, int *search)
{
    RpAtomic *a = atomic;
    int count;

    if (a->geometry && (a->flags & 4)) {
        count = search[1];
        if (count == search[0]) {
            search[2] = (int)atomic;
            return 0;
        }
        search[1] = ++count;
        return atomic;
    }
    return atomic;
}
