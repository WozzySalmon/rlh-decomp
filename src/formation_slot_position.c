/* formation_slot_position 0x1264c0: UNCHECKED (match_check.py: NO MATCH, 128 words differ, ours 167 words, original 168; the list walk and its registers match through +0x88 and the row base sits in the beql delay slot, but the rank/row scheduling, the squad mask's register choice and the vector block's loads and stores still differ).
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
    register FormationNode *head asm("$16"); /* nudge: head in s0 */
    register FormationNode *node asm("$5"); /* nudge: walker in a1 */
    register FormationNode *found asm("$3"); /* nudge: node copy in v1 */
    register Creature *leader asm("$8"); /* nudge: leader in t0 */
    register Creature *leader_copy asm("$10"); /* nudge: leader copy in t2 */
    register Creature *current asm("$6"); /* nudge: candidate in a2 */
    register FormationNode *next asm("$2"); /* nudge: next pointer in v0 before the walker copy */
    SquadRecord *squad;
    RwV3d *vec;
    register char *base asm("$4"); /* nudge: row base in a0 */
    register float up asm("$f1"); /* nudge: first forward load in f1 */
    float dx;
    float dy;
    float spacing;
    int rank;
    int leader_rank;
    int ok;

    if ((unsigned int)creature->formation_index >= 32)
        goto fail;
    head = formation_rows[creature->formation_index].members;
    found = head;
    if (head == 0)
        goto fail;
    leader = head->creature;
    leader_copy = leader;
    asm volatile("" : : "r"(leader_copy)); /* nudge: keep the leader copy before the test */
    if (leader == creature)
        goto fail;
    next = head->next;
    if (next == 0)
        goto set_current;
    node = next;
loop:
    found = node;
    current = found->creature;
    if (current == creature)
        goto found_it;
    next = found->next;
    asm("" : "=&r"(next) : "0"(next)); /* nudge: keep the loaded next pointer separate from the walker */
    node = next;
    if (next != 0)
        goto loop;
    asm volatile("" : : "r"(node)); /* nudge: keep the walker live on the fall-through so the branch is plain */
    goto check;
set_current:
    current = leader;
check:
    if (current != creature)
        goto fail;
found_it:
    base = (char *)formation_rows;
    rank = found->rank;
    found = (FormationNode *)(base + ((unsigned int)creature->formation_index << 4));
    leader_rank = head->rank;
    spacing = ((FormationRow *)found)->spacing;
    if ((unsigned int)rank >= 33)
        goto fail;
    squad = &squad_records[((FormationRow *)found)->squad];
    ok = (((int)squad->slots_used >> rank) & 1) == 0;
    if (ok == 0)
        goto body;
fail:
    return 0;
body:
    dx = (squad->slot[rank].x - squad->slot[leader_rank].x) * spacing;
    dy = (squad->slot[rank].y - squad->slot[leader_rank].y) * spacing;
    if (leader_copy->attach != 0) {
        vec = (RwV3d *)((char *)path_point_position(leader_copy->attach) + 32);
        up = vec->x;
    } else {
        vec = (RwV3d *)((char *)head->creature + 128);
        up = vec->x;
    }
    fwd.x = up;
    fwd.y = vec->y;
    fwd.z = vec->z;
    asm volatile("" ::: "memory");
    ahead.x = dy * fwd.x;
    ahead.y = dy * fwd.y;
    ahead.z = dy * fwd.z;
    if (head->creature->attach != 0) {
        vec = (RwV3d *)path_point_position(head->creature->attach);
        back.x = -vec->x;
        back.z = -vec->z;
    } else {
        vec = &head->creature->back_axis;
        back.x = -vec->x;
        back.z = -vec->z;
    }
    back.y = -vec->y;
    asm volatile("" ::: "memory");
    side.x = dx * back.x;
    side.y = dx * back.y;
    side.z = dx * back.z;
    offset.x = ahead.x + side.x;
    offset.y = ahead.y + side.y;
    offset.z = ahead.z + side.z;
    if (head->creature->attach != 0)
        vec = actor_target_position(head->creature->attach);
    else
        vec = &head->creature->pos;
    ahead.x = vec->x + offset.x;
    ahead.y = vec->y + offset.y;
    ahead.z = vec->z + offset.z;
    out->x = ahead.x;
    out->y = ahead.y;
    out->z = ahead.z;
    return 1;
}
