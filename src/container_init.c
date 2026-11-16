/* container_init 0x100ec0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Init of the container: when the actor's model group (+0xd4) isn't the record's model word (ContainerData.model,
 * +0x168) and that word isn't in 537 to 548, calls actor_change_model with it; then sets the state (+0x270) to 0
 * (idle). The 537 to 548 range's meaning is open (verified: disassembly). */
#include "container.h"

void container_init(Actor *actor)
{
    int model = CONTAINER_DATA(actor)->model;

    if (actor->model != model && (unsigned int)(model - 537) >= 12)
        actor_change_model(actor, model);
    ACTOR_STATE(actor) = CONTAINER_IDLE;
}
