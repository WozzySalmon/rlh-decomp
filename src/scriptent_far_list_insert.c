/* scriptent_far_list_insert 0x102cd0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Inserts an actor into the far-actor list (far_list, up to 18 entries, farthest first) ordered by its squared
 * distance to the controlled actor (positions as actor_distance_xz takes them, re-evaluated per use). Does nothing
 * when the list is full. The tail entries move down one place through a stack copy of the whole list (two memcpy
 * calls) (verified: disassembly; role inferred). The first argument is ignored. The position lookups are an inline
 * function so that all twelve calls are expanded before the arithmetic, as in the original (verified). */
#include "scriptent.h"
#include "gameplay.h"
#include "system.h"

/* An inline function, not a macro: the compiler expands every call of an expression before its arithmetic, as the
 * original's order shows (all twelve position lookups first). */
static inline RwV3d *world_pos(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

#define WORLD_POS(a) world_pos(a)
#define SQ_DIFF(axis) ((WORLD_POS(actor)->axis - WORLD_POS(controlled_actor)->axis) \
                       * (WORLD_POS(actor)->axis - WORLD_POS(controlled_actor)->axis))

void scriptent_far_list_insert(void *scratch, Actor *actor)
{
    FarEntry buffer[FAR_LIST_MAX];
    float distance_sq;
    int i;

    if (far_list_count < FAR_LIST_MAX) {
        distance_sq = SQ_DIFF(x) + SQ_DIFF(y) + SQ_DIFF(z);
        for (i = 0; i < far_list_count + 1; i++) {
            if (far_list[i].distance_sq < distance_sq) {
                if (far_list_count - i > 0) {
                    memcpy(buffer, far_list, far_list_count * 8);
                    memcpy(&far_list[i + 1], &buffer[i], (far_list_count - i) * 8);
                    far_list[i].distance_sq = distance_sq;
                    far_list[i].actor = actor;
                } else {
                    far_list[i].distance_sq = distance_sq;
                    far_list[i].actor = actor;
                }
                break;
            }
        }
        far_list_count++;
    }
}
