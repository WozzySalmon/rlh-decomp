/* cct_init 0x100748: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Init of the CCT: the common script entity init, then gives the actor the model
 * group in the first word of its data (+0x168, CctData.model; verified: disassembly). */
#include "cct.h"

void cct_init(Actor *actor)
{
    scriptent_init_common(actor);
    actor_change_model(actor, CCT_DATA(actor)->model);
}
