/* actor_rotate_y 0x110040: Turns the actor's matrix about its Y axis by `angle` (2048 steps to a turn). */
#include "path.h"

void actor_rotate_y(Actor *actor, int angle)
{
    RwMatrix *m = ACTOR_MATRIX(actor);

    matrix_turn_y(m, m, angle);
}
