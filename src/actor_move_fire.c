/* actor_move_fire 0x102008: the actor mover fires: moves the actor named
 * by actor +0x1a0 to this entity's position (message 0x2e) and matrix
 * (0x2f), puts it in this entity's world section (or finds the section
 * from a point just above/below it when this one has none), clears its
 * flag 8 and syncs this entity's body. */
#include "scriptent.h"
#include "system.h"
#include "screen.h"

void actor_move_fire(Actor *actor)
{
    Actor *target = actor_by_decl_index(OFS(actor, int, 0x1a0));
    RwV3d pos;
    RwMatrix matrix;
    RwV3d probe;
    RwV3d *p;
    RwMatrix *m;
    float up;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos = *p;
    m = actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)&actor->right;
    matrix = *m;
    actor_send_message(target, actor, 0x2e, (int)&pos, 0);
    actor_send_message(target, actor, 0x2f, (int)&matrix, 0);
    actor_grid_move(&actor_grid, target);

    if (ACTOR_SECTION(actor) != -1) {
        ACTOR_SECTION(target) = ACTOR_SECTION(actor);
    } else if (ACTOR_KIND(actor) != 0xb) {
        p = target->attach ? actor_target_position(target->attach) : &target->pos;
        probe = *p;
        up = target->attach ? ((float *)path_point_position(target->attach))[5] : target->body_pos.y;
        probe.y += (up >= 0.0f) ? 1.0f : -1.0f;   /* a point one unit along the target's up axis */
        if (!((ACTOR_KIND(target) == 9 || ACTOR_KIND(target) == 0x36) && OFS(target, int, 0x1a0) != -1))
            ACTOR_SECTION(target) = world_section_at_fn(&probe, ACTOR_SECTION(target));
    }
    target->flags2 &= ~8u;
    body_sync_to_actor(actor);
    debug_printf("Moving actor %d\n", OFS(actor, int, 0x1a0));
}
