/* spawn_copy 0x103268: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the new actor is also
 * kept in a variable of its own, which is what is returned).
 * Creates a copy of the actor named by the spawner's template slot i (actor_create with the template's kind and data
 * block) at the spawner's (or the template's) position and matrix. Creatures (kind 7) are refused when the creature
 * cap would be exceeded and no room can be made; the vermin count towards it. The copy remembers the spawner
 * (+0x178) and gets message 0x2b with the slot's value; the spawner's counters rise and its pending clip plays.
 * Returns the copy, or 0 when refused. The actor's kind is read as an enum (inferred: it is kept past the int stores
 * of the loop). */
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
    Actor *copy = actor_by_decl_index(d->template_decl[slot]);   /* the actor to copy, then the copy */
    Actor *result;
    RwV3d *pos;
    RwMatrix *matrix;
    int message;

    {
        Actor *vermin;

        spawn_list_length = 0;
        for (vermin = kind_lists[KIND_VERMIN].first; vermin; vermin = vermin->next_of_kind)
            spawn_list_length++;
    }
    if (*(KindE *)&copy->kind == KIND_CREATURE
        && !(creature_spawned_count + spawn_list_length < creature_cap)
        && game_state != 0x44
        && !scriptent_make_room_under_cap())
        return 0;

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
    result = copy;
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
    return result;
}
