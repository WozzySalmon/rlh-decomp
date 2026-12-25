/* spawn_copy 0x103268: a plainer start than src/ (2026-12-24): 7 instructions differ, lined up, all right after the first call.
 * The list it counts is the vermin's (kind_lists[KIND_VERMIN]; 0x33da64 is that entry's `first`), and the actor's kind is read
 * as an enum (inferred: it is kept past the int stores of the loop). Built as C++.
 * Left: after the call the original keeps the result first (`move s0,v0`), then builds the list's address in v0. It comes out
 * so, word for word, when something that leaves no code tests the result for null there (found by a random search: e.g.
 * `if (copy == 0) n = 0;` with n 0 already); what stood there is open. A debug stub there gives the order, but moves the
 * prologue's register saves. */
#define BUILT_AS_CXX
#include "scriptent.h"
#include "actor_kind.h"
#include "screen.h"
#include "shadow.h"

OWN(0x40f53c, int creature_spawned_count);   /* creature.h names it */
OWN(0x40f540, int spawn_list_length);        /* scriptent.h names it */

/* the actor's kind as an enum: read before the loop and kept past its int stores, as in the original */
typedef enum KindE { KIND_FIRST_, KIND_LAST_ = 1000 } KindE;

Actor *spawn_copy(Actor *spawner, int slot)
{
    SpawnerData *d = SPAWNER(spawner);
    Actor *copy = actor_by_decl_index(d->template_decl[slot]);
    RwV3d *pos;
    RwMatrix *matrix;
    int message;

    { Actor *node; spawn_list_length = 0; for (node = kind_lists[KIND_VERMIN].first; node; node = node->next_of_kind) spawn_list_length++; }
    if (*(KindE *)&copy->kind == KIND_CREATURE && !(creature_spawned_count + spawn_list_length < creature_cap) && game_state != 0x44 && !scriptent_make_room_under_cap()) return 0;

    if (d->messages[1] == -1 && d->messages[2] == -1 && d->messages[3] == -1)
        message = d->messages[0];   /* only slot 0 carries a value: it goes to every copy */
    else
        message = *(d->messages + slot);

    pos = d->at_template
        ? (copy->attach ? actor_target_position(copy->attach) : &copy->pos)
        : (spawner->attach ? actor_target_position(spawner->attach) : &spawner->pos);
    matrix = d->at_template
        ? (copy->attach ? (RwMatrix *)path_point_position(copy->attach) : (RwMatrix *)&copy->right)
        : (spawner->attach ? (RwMatrix *)path_point_position(spawner->attach) : (RwMatrix *)&spawner->right);
    copy = actor_create(copy->kind, 0, pos, matrix, ACTOR_DATA(copy), 0, 0);
    shadow_add_spawned(copy);
    OFS(copy, Actor *, 0x178) = spawner;
    if (message != 0xffffffff)
        actor_send_message(copy, 0, 0x2b, message, 0);
    d->total++;
    d->busy++;
    if (copy && d->clip_pending) {
        actor_start_clip(spawner, 0x68, 0x12);
        d->clip_pending = 0;
    }
    if (*(KindE *)&copy->kind == KIND_CREATURE)
        creature_spawned_count++;
    return copy;
}
