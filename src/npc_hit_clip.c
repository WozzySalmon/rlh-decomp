/* npc_hit_clip 0x132320: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The hit reaction clip for the side the attacker is on (table npc_hit_clips), clip 0x3c when the model lacks it.
 */
#include "npc.h"
#include "creature.h"

int npc_hit_clip(Actor *actor, Actor *attacker)
{
    int side = actor_hit_side(actor, attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos, 0);
    int *clip = &npc_hit_clips[side];

    if (anim_clip_lookup(*clip, actor->anim->group))
        return *clip;
    return 60;
}
