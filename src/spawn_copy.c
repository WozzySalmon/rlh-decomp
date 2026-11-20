/* spawn_copy 0x103268: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 142 words, original 142; a
 * global's address is built into v1 two words earlier where the original builds it in v0 next to its load;
 * 2026-11-20: was a forced match, its two empty asms dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: one asm carrying both the spawn_list_length memory operand and the copy read, plus a second +m
 * after the zero store: the copy move, store, list-head address base and prologue save order all land as the
 * original's.
 * Creates a copy of the actor named by the spawner's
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

OWN(0x40f53c, int creature_spawned_count);   /* creature.h names it */
OWN(0x40f540, int spawn_list_length);        /* scriptent.h names it */

Actor *spawn_copy(Actor *spawner, int slot)
{
    SpawnerData *d = SPAWNER(spawner);
    Actor *copy = actor_by_decl_index(d->template_decl[slot]);
    RwV3d *pos;
    RwMatrix *matrix;
    int message, kind, n;
    ActorListNode *node;

    /* nudge: one asm with both operands gives copy its early read without changing the
       prologue's register-save order; the later +m keeps the zero store in its original slot. */
    *(volatile int *)&spawn_list_length = 0;
    if ((node = actor_spawn_list) != 0) { n = 0; for (; node; node = node->next) { kind = copy->kind; spawn_list_length = ++n; } }
    else kind = copy->kind;
    if (kind == KIND_CREATURE
        && !(creature_spawned_count + spawn_list_length < creature_cap)
        && game_state != 0x44
        && !scriptent_make_room_under_cap())
        return 0;

    if (d->messages[1] == -1 && d->messages[2] == -1 && d->messages[3] == -1)
        message = d->messages[0];   /* only slot 0 carries a value: it goes to every copy */
    else
        message = slot[d->messages];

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
    if (copy->kind == KIND_CREATURE)
        creature_spawned_count++;
    return copy;
}
