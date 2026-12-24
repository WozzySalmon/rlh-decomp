/* creature_death_spawn 0x11e560: when a creature with field_234 == 0 and a
 * model scale above 0.125 dies, it leaves up to two smaller copies of
 * itself (kind 7, scale x 0.375, health x 0.375 + 1.5) while fewer than 4
 * creatures are alive: the first behind it (at the floor below, 0.1 of its
 * body size back), the second the other way. Each is created from a copy of
 * the creature's data block (+0x168..+0x268), set to leap to a point one
 * radius further along; if a wall is in the way the dying creature goes to
 * CREATURE_STATE_IDLE instead. The copies are flagged not counted and take
 * creature_split_link. (inferred from the disassembly) */
#include "creature.h"
#include "actor_kind.h"
#include "collision.h"
#include "world.h"
#include "system.h"

static void back_vector(Creature *creature, RwV3d *out)
{
    float *m = creature->attach ? (float *)path_point_position(creature->attach) : (float *)&creature->back_axis;

    out->x = -m[0];
    out->y = -m[1];
    out->z = -m[2];
}

static Actor *death_spawn_copy(Creature *creature, RwV3d *pos, RwV3d *to, void *buf, float size)
{
    Actor *copy = actor_create(KIND_CREATURE, creature->type, pos,
                               (RwMatrix *)(creature->attach ? (void *)path_point_position(creature->attach) : (void *)&creature->back_axis),
                               buf, 0, 0);

    actor_scale_to_size(copy, 1, size);
    if (collision_line_hits_world(world_sections[WORLD_BASE].world, pos, to) == 0)
        creature_leap_attack(copy, to);
    else
        creature->state = CREATURE_STATE_IDLE;
    return copy;
}

void creature_death_spawn(Creature *creature)
{
    /* The frame is laid out as the original's (496 bytes): the data block
     * copy is what actor_create reads, and reads past. */
    struct {
        RwV3d pos; float pad_pos;
        RwV3d to; float pad_to;
        RwV3d off; float pad_off;
        RwV3d off2; float pad_off2;
        char data[0x100];
        RwV3d tmp;
    } L;
    RwV3d *p;
    float step, radius, scale, size;
    Actor *copy;
    unsigned int health;

    if (creature->field_234 != 0)
        return;
    if (dpcmp(fptodp(creature->model_scale), 1e-6) < 0)
        creature->model_scale = 1.0f;
    if (!(0.125f < creature->model_scale))
        return;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    step = ((float *)creature->held)[0x50 / 4] * 0.1f;
    back_vector(creature, &L.off);
    L.to.x = step * L.off.x;
    L.to.y = step * L.off.y;
    L.to.z = step * L.off.z;
    L.to.x = p->x - L.to.x;
    L.to.y = p->y - L.to.y;
    L.to.z = p->z - L.to.z;
    L.to.y = L.to.y + 1.0f;
    L.pos.x = L.to.x; L.pos.y = L.to.y; L.pos.z = L.to.z;
    L.pos.y = collision_floor_height_below(&L.to, 0, 10.0f);
    radius = ACTOR_FIELD(creature, float, 0x130);
    back_vector(creature, &L.off2);
    L.off.x = radius * L.off2.x;
    L.off.y = radius * L.off2.y;
    L.off.z = radius * L.off2.z;
    L.to.z = L.pos.z - L.off.z;
    L.to.x = L.pos.x - L.off.x;
    L.to.y = L.pos.y - L.off.y;
    scale = creature->model_scale;
    memcpy(L.data, &creature->template_model, 0x100);
    size = scale * 0.375f;
    *(int *)(L.data + 0xb4) = 0;
    if (creature_live_count >= 4)
        return;
    health = *(unsigned int *)(L.data + 0x18);
    *(int *)(L.data + 0x38) = 0;
    *(int *)(L.data + 0x14) = (int)((float)health * 0.375f + 1.5f);
    *(int *)(L.data + 0x18) = *(int *)(L.data + 0x14);
    copy = death_spawn_copy(creature, &L.pos, &L.to, L.data, size);
    copy->flags2 |= CREATURE2_NOT_COUNTED;
    ((Creature *)copy)->link = &creature_split_link;
    creature_live_count = creature_live_count + 1;
    if (creature_live_count >= 4)
        return;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    step = ((float *)creature->held)[0x50 / 4] * 0.1f;
    radius = ACTOR_FIELD(creature, float, 0x130);
    back_vector(creature, &L.off2);
    L.off2.x = step * L.off2.x;
    L.off2.y = step * L.off2.y;
    L.off2.z = step * L.off2.z;
    L.pos.x = p->x + L.off2.x;
    L.pos.y = p->y + L.off2.y;
    L.pos.z = p->z + L.off2.z;
    back_vector(creature, &L.off2);
    L.off.x = radius * L.off2.x;
    L.off.y = radius * L.off2.y;
    L.off.z = radius * L.off2.z;
    L.to.x = L.pos.x + L.off.x;
    L.to.y = L.pos.y + L.off.y;
    L.to.z = L.pos.z + L.off.z;
    L.tmp = L.to;
    copy = death_spawn_copy(creature, &L.pos, &L.to, L.data, size);
    ((Creature *)copy)->link = &creature_split_link;
    copy->flags2 |= CREATURE2_NOT_COUNTED;
    creature_live_count = creature_live_count + 1;
}
