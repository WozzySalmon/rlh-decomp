/* spawn_copy 0x103268: creates a copy of the actor named by the spawner's
 * template slot i (actor_create with the template's kind and data block) at
 * the spawner's (or the template's) position and matrix. Creatures (kind 7)
 * are refused when the creature cap would be exceeded and no room can be
 * made. The copy remembers the spawner (+0x178) and gets message 0x2b with
 * the slot's value; the spawner's counters rise and its pending clip plays.
 * Returns the copy, or 0 when refused. */
#include "scriptent.h"
#include "actor_kind.h"
#include "screen.h"
#include "shadow.h"


Actor *spawn_copy(Actor *spawner, int slot)
{
    SpawnerData *d = SPAWNER(spawner);
    Actor *tmpl = actor_by_decl_index(d->template_decl[slot]);
    Actor *copy, *src;
    ActorListNode *node;
    RwV3d *pos;
    RwMatrix *matrix;
    int message;

    spawn_list_length = 0;
    for (node = actor_spawn_list; node; node = node->next)
        spawn_list_length++;
    if (ACTOR_KIND(tmpl) == KIND_CREATURE
        && !(creature_spawned_count + spawn_list_length < creature_cap)
        && game_state != 0x44
        && !scriptent_make_room_under_cap())
        return 0;

    if (d->messages[1] == -1 && d->messages[2] == -1 && d->messages[3] == -1)
        message = d->messages[0];   /* only slot 0 carries a value: it goes to every copy */
    else
        message = d->messages[slot];

    src = d->at_template ? tmpl : spawner;
    pos = src->attach ? actor_target_position(src->attach) : &src->pos;
    matrix = src->attach ? (RwMatrix *)path_point_position(src->attach) : (RwMatrix *)&src->right;
    copy = actor_create(ACTOR_KIND(tmpl), 0, pos, matrix, ACTOR_DATA(tmpl), 0, 0);
    shadow_add_spawned(copy);
    OFS(copy, Actor *, 0x178) = spawner;
    if (message != -1)
        actor_send_message(copy, 0, 0x2b, message, 0);
    d->total++;
    d->counter++;
    if (copy && d->clip_pending) {
        actor_start_clip(spawner, 0x68, 0x12);
        d->clip_pending = 0;
    }
    if (ACTOR_KIND(copy) == KIND_CREATURE)
        creature_spawned_count++;
    return copy;
}
