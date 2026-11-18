/* formation_slot_position 0x1264c0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the row is
 * addressed through two subscript expressions, and the remaining pins hold the leader and vector values in the
 * original's registers).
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
    FormationNode *head;
    register FormationNode *node asm("$5"); /* nudge: walker in a1 */
    register FormationNode *found asm("$3"); /* nudge: node copy in v1 */
    register Creature *leader asm("$8"); /* nudge: leader in t0 */
    register Creature *leader_copy asm("$10"); /* nudge: leader copy in t2 */
    RwV3d *staged;
    RwV3d *bp;
    RwV3d *fp;
    register RwV3d *pp asm("$3"); /* nudge: final position base in v1 */
    register float sx asm("$f3"); /* nudge: first side product in f3 */
    float sy;
    Creature *current;
    FormationNode *next;
    SquadRecord *squad;
    int squad_index;
    char *base;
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
    node = next;
    if (next != 0)
        goto loop;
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
        float px;
        float py;
        float pz;
        float ox;
        float oy;
        float oz;
        px = pp->x;
        py = pp->y;
        pz = pp->z;
        ox = offset.x;
        oy = offset.y;
        oz = offset.z;
        ahead.x = px + ox;
        ahead.y = py + oy;
        ahead.z = pz + oz;
    }
    out->x = ahead.x;
    out->y = ahead.y;
    out->z = ahead.z;
    return 1;
}
