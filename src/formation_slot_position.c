/* formation_slot_position 0x1264c0: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * Computes the world position of a follower's slot in its formation (verified: disassembly). Fails (0) for a
 * creature in no formation, the formation's leader, one not on the list, a rank past 32, or a rank the squad
 * record's mask has no place for. Otherwise the slot's offset from the leader's place in the squad record,
 * scaled by the formation's spacing, is split into the leader's forward axis (times the slot's second coordinate)
 * and its negated right axis (times the first); the position is the leader's plus that, written to *out; returns
 * 1. The leader's axes come from its attachment's matrix when it has one (verified; the matrix row +0x20, and its
 * position at +0x90, both open). The squad table pointer at gp-30920 is read-only here (verified). */
#include "creature.h"

OWN(0x40f6a8, SquadRecord *squad_records);

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void add_vec3(RwV3d *out, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

int formation_slot_position(Creature *creature, RwV3d *out)
{
    RwV3d offset;
    RwV3d ahead;
    RwV3d fwd;
    RwV3d side;
    RwV3d back;
    FormationNode *head;
    FormationNode *node;
    RwV3d *pp;
    SquadRecord *squad;
    int squad_index;
    float dx;
    float dy;
    float spacing;
    int rank;
    int leader_rank;
    int missing;

    if ((unsigned int)creature->formation_index >= 32)
        return 0;
    head = formation_rows[creature->formation_index].members;
    if (head == 0)
        return 0;
    node = head;
    if (head->creature == creature)
        return 0;
    for (; node->creature != creature && node->next != 0; node = node->next)
        ;
    if (node->creature != creature)
        return 0;
    rank = node->rank;
    leader_rank = head->rank;
    squad_index = formation_rows[creature->formation_index].squad;
    spacing = formation_rows[creature->formation_index].spacing;
    if ((unsigned int)rank >= 33)
        return 0;
    /* nudge: index first in address sum */
    squad = (SquadRecord *)((int)squad_index * (int)sizeof(SquadRecord) + (int)squad_records);
    missing = (((int)squad->slots_used >> rank) & 1) == 0;
    if (missing)
        return 0;

    dx = (squad->slot[rank].x - squad->slot[leader_rank].x) * spacing;
    dy = (squad->slot[rank].y - squad->slot[leader_rank].y) * spacing;
    if (head->creature->attach != 0) {
        copy_vec3(&fwd, &((RwMatrix *)path_point_position(head->creature->attach))->at);
    } else {
        copy_vec3(&fwd, &((Actor *)head->creature)->forward);
    }
    ahead.x = dy * fwd.x;
    ahead.y = dy * fwd.y;
    ahead.z = dy * fwd.z;
    if (head->creature->attach != 0) {
        neg_vec3(&back, &((RwMatrix *)path_point_position(head->creature->attach))->right);
    } else {
        neg_vec3(&back, &head->creature->back_axis);
    }
    side.x = dx * back.x;
    side.y = dx * back.y;
    side.z = dx * back.z;
    offset.x = ahead.x + side.x;
    offset.y = ahead.y + side.y;
    offset.z = ahead.z + side.z;
    if (head->creature->attach != 0)
        pp = actor_target_position(head->creature->attach);
    else
        pp = &head->creature->pos;
    add_vec3(&ahead, pp, &offset);
    out->x = ahead.x;
    out->y = ahead.y;
    out->z = ahead.z;
    return 1;
}
