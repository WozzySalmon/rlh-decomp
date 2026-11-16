/* formation_slot_position 0x1264c0: UNCHECKED (match_check.py: NO MATCH, 157 words differ, ours 143 words,
 * original 168; the original keeps head in s0 and the leader in t0, has a per-pass copy of the list node (v1 =
 * a1), rotates its list loop the other way, and stores its three vectors to the stack and reloads them; ours keeps
 * the leader in s0 instead).
 * Computes the world position of a follower's slot in its formation (verified: disassembly). Fails (0) for a creature
 * in no formation, the formation's leader, one not on the list, a rank past 32, or a rank the squad record's mask has
 * no place for. Otherwise the slot's offset from the leader's place in the squad record, scaled by the formation's
 * spacing, is split into the leader's forward axis (times the slot's second coordinate) and its negated right axis
 * (times the first); the position is the leader's plus that, written to *out; returns 1. The leader's axes come from
 * its attachment's matrix when it has one (verified; the matrix row +0x20, and its position at +0x90, both open).
 * The squad table pointer at gp-30920 is read-only here (verified). */
#include "creature.h"

OWN(0x40f6a8, SquadRecord *squad_records);

int formation_slot_position(Creature *creature, RwV3d *out)
{
    RwV3d offset;
    RwV3d ahead;
    RwV3d fwd;
    RwV3d side;
    RwV3d back;

    if ((unsigned int)creature->formation_index < 32) {
        FormationNode *head = formation_rows[creature->formation_index].members;

        if (head != 0) {
            FormationNode *node;
            Creature *leader = head->creature;
            Creature *current = leader;

            if (leader != creature) {
                node = head->next;
                if (node != 0) {
                    do {
                        current = node->creature;
                        if (current == creature)
                            break;
                        node = node->next;
                    } while (node != 0);
                }
                if (current == creature) {
                    int rank = node->rank;
                    int leader_rank = head->rank;
                    float spacing = formation_rows[creature->formation_index].spacing;

                    if ((unsigned int)rank < 33) {
                        SquadRecord *squad = &squad_records[formation_rows[creature->formation_index].squad];

                        if ((squad->slots_used >> rank) & 1) {
                            float dx = (squad->slot[rank].x - squad->slot[leader_rank].x) * spacing;
                            float dy = (squad->slot[rank].y - squad->slot[leader_rank].y) * spacing;
                            RwV3d *vec;

                            if (leader->attach)
                                vec = (RwV3d *)((char *)path_point_position(leader->attach) + 32);
                            else
                                vec = (RwV3d *)((char *)leader + 128);
                            fwd.x = vec->x;
                            fwd.y = vec->y;
                            fwd.z = vec->z;
                            ahead.x = dy * fwd.x;
                            ahead.y = dy * fwd.y;
                            ahead.z = dy * fwd.z;
                            if (leader->attach)
                                vec = (RwV3d *)path_point_position(leader->attach);
                            else
                                vec = &leader->back_axis;
                            back.x = -vec->x;
                            back.y = -vec->y;
                            back.z = -vec->z;
                            side.x = dx * back.x;
                            side.y = dx * back.y;
                            side.z = dx * back.z;
                            offset.x = ahead.x + side.x;
                            offset.y = ahead.y + side.y;
                            offset.z = ahead.z + side.z;
                            if (leader->attach)
                                vec = actor_target_position(leader->attach);
                            else
                                vec = &leader->pos;
                            out->x = vec->x + offset.x;
                            out->y = vec->y + offset.y;
                            out->z = vec->z + offset.z;
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
