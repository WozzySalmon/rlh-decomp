/* formation_slot_position 0x1264c0: UNCHECKED (match_check.py: NO MATCH, 167 words differ, ours 143 words, original 168; the original's loop, register use and the order of its loads differ from ours; the squad record reads, the vectors and the result are the same by reading).
 * Computes the world position of a follower's slot in its formation (verified: disassembly). Fails (0) for a creature
 * in no formation, the formation's leader, one not on the list, a rank past 32, or a rank the squad record's mask has
 * no place for. Otherwise the slot's offset from the leader's place in the squad record, scaled by the formation's
 * spacing, is split into the leader's forward axis (times the slot's second coordinate) and its negated right axis
 * (times the first); the position is the leader's plus that, written to *out; returns 1. The leader's axes come from
 * its attachment's matrix when it has one (verified). The squad table pointer at gp-30920 is read-only here
 * (verified). */
#include "creature.h"

OWN(0x40f6a8, SquadRecord *squad_records);

int formation_slot_position(Creature *creature, RwV3d *out)
{
    FormationNode *head, *node;
    Creature *leader;
    SquadRecord *squad;
    float spacing, dx, dy;
    int rank, leader_rank, idx;
    RwV3d offset;
    RwV3d ahead;
    RwV3d fwd_copy;
    RwV3d side;
    RwV3d back;
    RwV3d *vec;
    RwMatrix *m;

    idx = creature->formation_index;
    if ((unsigned int)idx >= 32)
        return 0;
    head = formation_rows[idx].members;
    if (head == 0)
        return 0;
    leader = head->creature;
    if (leader == creature)
        return 0;
    for (node = head->next; node != 0; node = node->next)
        if (node->creature == creature)
            break;
    if (node == 0)
        return 0;
    rank = node->rank;
    leader_rank = head->rank;
    spacing = formation_rows[idx].spacing;
    squad = &squad_records[formation_rows[idx].squad];
    if ((unsigned int)rank > 32)
        return 0;
    if (!((squad->slots_used >> rank) & 1))
        return 0;
    dx = (squad->slot[rank].x - squad->slot[leader_rank].x) * spacing;
    dy = (squad->slot[rank].y - squad->slot[leader_rank].y) * spacing;
    if (leader->attach) {
        m = path_point_position(leader->attach);
        vec = (RwV3d *)((char *)m + 32);
    } else {
        vec = (RwV3d *)((char *)leader + 128);
    }
    fwd_copy.x = vec->x;
    fwd_copy.y = vec->y;
    fwd_copy.z = vec->z;
    ahead.x = dy * fwd_copy.x;
    ahead.y = dy * fwd_copy.y;
    ahead.z = dy * fwd_copy.z;
    if (head->creature->attach) {
        m = path_point_position(head->creature->attach);
        vec = (RwV3d *)m;
    } else {
        vec = &head->creature->back_axis;
    }
    back.x = -vec->x;
    back.z = -vec->z;
    back.y = -vec->y;
    side.x = dx * back.x;
    side.y = dx * back.y;
    side.z = dx * back.z;
    offset.x = ahead.x + side.x;
    offset.y = ahead.y + side.y;
    offset.z = ahead.z + side.z;
    if (head->creature->attach)
        vec = actor_target_position(head->creature->attach);
    else
        vec = &head->creature->pos;
    out->x = ahead.x = vec->x + offset.x;
    out->y = ahead.y = vec->y + offset.y;
    out->z = ahead.z = vec->z + offset.z;
    return 1;
}
