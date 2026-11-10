/* actor_rotate_y_about_pivot 0x1942d0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Moves the actor's matrix (+0x60) to
 * `pivot` (in its own frame), turns it by `angle` steps about Y, and moves
 * it back (verified). */
#include "path.h"

void actor_rotate_y_about_pivot(Actor *actor, int angle, RwV3d *pivot)
{
    RwMatrix *m = ACTOR_MATRIX(actor);

    matrix_translate_local(m, m, pivot->x, pivot->y, pivot->z);
    matrix_turn_y(m, m, angle);
    matrix_translate_local(m, m, -pivot->x, -pivot->y, -pivot->z);
}
