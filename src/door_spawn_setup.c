/* door_spawn_setup 0x101338: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Door-spawn setup: counts the kind-1 actors whose declaration index (+0x1d8)
 * names this actor, allocates a list for that many, fills it with the kind-1 actors that answer message 0x78
 * (120) with a nonzero value, then makes the item-0x2a actor (kind 7) at the attached position (or the actor's),
 * sends it messages 0x7d (125) and 0x26 (38, 5000), keeps it in the data and sets flag 0x80000 on it
 * (verified: disassembly; roles inferred). */
#include "scriptent.h"
#include "actor_kind.h"
#include "attach.h"
#include "item.h"
#include "mem.h"
#include "save.h"

/* The original ignores actor_send_message's result and its registers show it treated as void here (verified:
 * with the int result the compiler picks other registers); include/actor.h declares it int and must not change. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

void door_spawn_setup(Actor *actor)
{
    DoorSpawnData *d = DOOR_SPAWN(actor);
    int count = 0;
    int i;
    Actor **list;
    int n;
    Actor *spawn;
    RwV3d *pos;
    void *matrix;

    for (i = 0; i < *actor_list_count; i++) {
        if (actor_list_at(&actor_list_pool, i)->kind == KIND_ACTOR_SPAWN) {
            if (actor_by_decl_index(ACTOR_FIELD(actor_list_at(&actor_list_pool, i), int, 0x1d8)) == actor)
                count++;
        }
    }
    d->list_count = count;
    list = (Actor **)mem_alloc_tracked(count * 4);
    d->list = list;
    n = 0;
    for (i = 0; i < *actor_list_count; i++) {
        if (actor_list_at(&actor_list_pool, i)->kind == KIND_ACTOR_SPAWN) {
            int answer = 0;

            send_message(actor_list_at(&actor_list_pool, i), actor, 120, (int)&answer, 0);
            if (answer) {
                list[n] = actor_list_at(&actor_list_pool, i);
                n++;
            }
        }
    }
    if (actor->attach)
        pos = actor_target_position(actor->attach);
    else
        pos = &actor->pos;
    if (actor->attach)
        matrix = path_point_position(actor->attach);
    else
        matrix = &actor->right;
    spawn = actor_create(KIND_CREATURE, 42, pos, matrix, item_template_find(42), 0, 0);
    send_message(spawn, actor, 125, 4, (void *)d->spawn_value);
    send_message(spawn, actor, MSG_SET_ARMOR, 5000, 0);
    d->spawn = spawn;
    spawn->flags |= 0x80000;
}
