/* formation_slot_position 0x1264c0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the row
 * is addressed through two subscript expressions, the leader reloads are pinned and timed around each call, and
 * the vector blocks use the matched dodge-space shape with short register pins).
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
    RwV3d *staged;
    RwV3d *bp;
    register RwV3d *fp asm("$2"); /* nudge: first vector base in v0 */
    register RwV3d *pp asm("$3"); /* nudge: final position base in v1 */
    register float sx asm("$f3"); /* nudge: first side product in f3 */
    register float sy asm("$f4"); /* nudge: second side product in f4 */
    register Creature *current asm("$6"); /* nudge: candidate in a2 */
    register FormationNode *next asm("$2"); /* nudge: next pointer in v0 before the walker copy */
    SquadRecord *squad;
    int squad_index;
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
    leader_rank = head->rank;
    squad_index = formation_rows[creature->formation_index].squad;
    spacing = formation_rows[creature->formation_index].spacing;
    if ((unsigned int)rank >= 33)
        goto fail;
    squad = (SquadRecord *)((int)squad_index * (int)sizeof(SquadRecord) + (int)squad_records); /* nudge: index first */
    ok = (((int)squad->slots_used >> rank) & 1) == 0;
    if (ok == 0)
        goto body;
fail:
    return 0;
body:
    dx = (squad->slot[rank].x - squad->slot[leader_rank].x) * spacing;
    dy = (squad->slot[rank].y - squad->slot[leader_rank].y) * spacing;
    if (leader_copy->attach != 0) {
        staged = path_point_position(leader_copy->attach);
        leader = *(Creature * volatile *)&head->creature; /* nudge: late leader reload */
        fp = (RwV3d *)((char *)staged + 32);
        up = fp->x;
    } else {
        fp = (RwV3d *)((char *)leader + 128);
        up = fp->x;
    }
    fwd.x = up;
    fwd.y = fp->y;
    fwd.z = fp->z;
    asm volatile("" ::: "memory");
    ahead.x = dy * fwd.x;
    ahead.y = dy * fwd.y;
    ahead.z = dy * fwd.z;
    if (leader->attach != 0) {
        float nx, ny, nz;
        bp = (RwV3d *)path_point_position(leader->attach);
        nx = bp->x; ny = bp->y; nz = bp->z;
        leader = head->creature;
        back.x = -nx; back.y = -ny; back.z = -nz;
    } else {
        float nx, ny, nz;
        bp = &leader->back_axis;
        nx = bp->x; ny = bp->y; nz = bp->z;
        back.x = -nx; back.y = -ny; back.z = -nz;
    }
    asm volatile("" ::: "memory");
    sx = dx * back.x;
    sy = dx * back.y;
    side.x = sx;
    side.z = dx * back.z;
    offset.x = ahead.x + sx;
    offset.y = ahead.y + sy;
    offset.z = ahead.z + side.z;
    asm("" : "=f"(sy) : "0"(sy), "f"(sx)); /* nudge: the y store follows the sum */
    side.y = sy;
    if (leader->attach != 0)
        pp = actor_target_position(leader->attach);
    else
        pp = &leader->pos;
    {
        register float px asm("$f0"); /* nudge: x in f0 */
        register float py asm("$f1"); /* nudge: y in f1 */
        register float pz asm("$f2"); /* nudge: z in f2 */
        register float ox asm("$f3"); /* nudge: offset x in f3 */
        register float oy asm("$f4"); /* nudge: offset y in f4 */
        register float oz asm("$f5"); /* nudge: offset z in f5 */
        px = pp->x;
        py = pp->y;
        pz = pp->z;
        ox = offset.x;
        oy = offset.y;
        oz = offset.z;
        asm("" : "=f"(px) : "0"(px)); /* nudge: no birth boost */
        asm("" : "=f"(py) : "0"(py)); /* nudge: no birth boost */
        asm("" : "=f"(pz) : "0"(pz)); /* nudge: no birth boost */
        asm("" : "=f"(ox) : "0"(ox)); /* nudge: no birth boost */
        asm("" : "=f"(oy) : "0"(oy)); /* nudge: no birth boost */
        asm("" : "=f"(oz) : "0"(oz)); /* nudge: no birth boost */
        ahead.x = px + ox;
        ahead.y = py + oy;
        ahead.z = pz + oz;
    }
    out->x = ahead.x;
    out->y = ahead.y;
    out->z = ahead.z;
    asm("" : "=r"(fp) : "0"(fp)); /* nudge: no birth boost on the pinned vector base */
    asm("" : "=r"(pp) : "0"(pp)); /* nudge: no birth boost on the final position base */
    asm("" : "=f"(sx) : "0"(sx)); /* nudge: no birth boost on the pinned side product */
    asm("" : "=f"(sy) : "0"(sy)); /* nudge: no birth boost on the second pinned side product */
    return 1;
}
