/* actor_spin_x 0x107440: turns the actor's matrix about its X axis by -angle (2048 steps to a turn). */
#include "path.h"


void actor_spin_x(Actor *actor, int angle)
{
    RwMatrix *m = ACTOR_MATRIX(actor);

    matrix_turn_x(m, m, -angle);
}
