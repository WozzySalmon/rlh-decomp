/* creature_death_spawn 0x11e560: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, the data block is copied as a struct, and it is built as C++).
 * When a creature with gibbed == 0 and a model scale above 0.125 dies, it leaves up to two smaller copies of
 * itself (kind 7, scale x 0.375, health x 0.375 + 1.5) while fewer than 4 creatures are alive: the first behind it
 * (at the floor below, 0.1 of its body size back), the second the other way. Each is created from a copy of the
 * creature's data block (+0x168..+0x268), set to leap to a point one radius further along; if a wall is in the way
 * the dying creature goes to CREATURE_STATE_IDLE instead. The copies are flagged not counted and take
 * creature_split_ai_record. (inferred from the disassembly) */
#define BUILT_AS_CXX
#include "creature.h"
#include "actor_kind.h"
#include "collision.h"
#include "world.h"
#include "system.h"
#include "body.h"
#include "maths.h"

/* The creature's data block (actor +0x168), copied whole for each smaller one; the words this function changes. */
typedef struct SpawnData {
    int words_00[5];             /* +0x00 declaration words 0 to 4, only copied to the split copies (verified:
                                  * creature_death_spawn) */
    int health;                  /* +0x14 */
    unsigned int health_max;     /* +0x18 */
    int words_1c[7];             /* +0x1c declaration words 7 to 13, only copied to the split copies (verified:
                                  * creature_death_spawn) */
    int shadow_type;             /* +0x38 (+0x1a0) cleared: the copies have no shadow (verified store) */
    int words_3c[30];            /* +0x3c declaration words 15 to 44, only copied to the split copies (verified:
                                  * creature_death_spawn) */
    int regen_percent;           /* +0xb4 (+0x21c) cleared: the copies are never knocked down (verified) */
    int words_b8[5];             /* +0xb8 (+0x220) the creature's words, only copied to the split copies (verified: this file) */
    int gibbed;                  /* +0xcc (+0x234) nonzero: a gibbed creature makes no copies (verified) */
    int words_d0[5];             /* +0xd0 (+0x238) the creature's words, only copied to the split copies (verified: this file) */
    AiRecord *ai;                /* +0xe4 (+0x24c) Creature.ai */
    int words_e8[6];             /* +0xe8 (+0x250) the creature's words, only copied to the split copies (verified: this file) */
} SpawnData;

/* The creature's back axis (its row, or its attachment's) turned round. */
static __inline__ void turned_back(RwV3d *o, Creature *c)
{
    if (c->attach)
        neg_vec3(o, &((RwMatrix *)path_point_position(c->attach))->right);
    else
        neg_vec3(o, (RwV3d *)&c->right);
}

/* o = the point k out along the creature's back axis, turned round, from `from`. */
static __inline__ void point_out(RwV3d *o, RwV3d *from, Creature *c, float k)
{
    RwV3d d;
    RwV3d f;

    turned_back(&f, c);
    times_vec3_each(&d, &f, k);
    add_vec3(o, from, &d);
}

void creature_death_spawn(Creature *creature)
{
    SpawnData *own = (SpawnData *)ACTOR_DATA(creature);
    PaddedVec pos;
    PaddedVec to;
    float size;
    Actor *copy;

    if (own->gibbed != 0)
        return;
    if ((double)creature->model_scale < 1e-6)
        creature->model_scale = 1.0f;
    if (!(creature->model_scale > 0.125f))
        return;
    {
        RwV3d *place = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        float step = ((Body *)((Actor *)creature)->body)->radius * 0.1f;
        PaddedVec f;

        turned_back(&f.v, creature);
        times_vec3_each(&to.v, &f.v, step);
        sub_vec3(&pos.v, place, &to.v);
    }
    pos.v.y += 1.0f;
    copy_vec3(&to.v, &pos.v);
    pos.v.y = collision_floor_height_below(&to.v, 0, 10.0f);
    {
        RwV3d *from = &pos.v;
        float radius = ((Actor *)creature)->bounding_radius;
        PaddedVec d;
        PaddedVec f;

        turned_back(&f.v, creature);
        times_vec3_each(&d.v, &f.v, radius);
        sub_vec3(&to.v, from, &d.v);
    }
    {
        SpawnData data;

        data = *own;
        size = creature->model_scale * 0.375f;
        data.regen_percent = 0;
        if (creature_live_count < 4) {
            {
                int health = (int)((float)data.health_max * 0.375f + 1.5f);

                data.health_max = health;
                data.health = health;
            }
            data.shadow_type = 0;
            copy = actor_create(KIND_CREATURE, creature->type, &pos.v, creature->attach ? (RwMatrix *)path_point_position(creature->attach) : (RwMatrix *)&creature->right, &data, 0, 0);
            actor_scale_to_size(copy, 1, size);
            if (collision_line_hits_world(world_sections[WORLD_BASE].world, &pos.v, &to.v))
                creature->state = CREATURE_STATE_IDLE;
            else
                creature_leap_attack(copy, &to.v);
            own = (SpawnData *)ACTOR_DATA(copy);
            own->ai = &creature_split_ai_record;
            copy->flags2 |= CREATURE2_NOT_COUNTED;
            creature_live_count++;
            if (creature_live_count < 4) {
                {
                    RwV3d *place = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
                    float step = ((Body *)((Actor *)creature)->body)->radius * 0.1f;
                    PaddedVec r;
                    PaddedVec d;
                    PaddedVec f;

                    turned_back(&f.v, creature);
                    times_vec3_each(&d.v, &f.v, step);
                    add_vec3(&r.v, place, &d.v);
                    copy_vec3(&pos.v, &r.v);
                }
                {
                    PaddedVec r;

                    point_out(&r.v, &pos.v, creature, ((Actor *)creature)->bounding_radius);
                    copy_vec3(&to.v, &r.v);
                }
                copy = actor_create(KIND_CREATURE, creature->type, &pos.v, creature->attach ? (RwMatrix *)path_point_position(creature->attach) : (RwMatrix *)&creature->right, &data, 0, 0);
                actor_scale_to_size(copy, 1, size);
                if (collision_line_hits_world(world_sections[WORLD_BASE].world, &pos.v, &to.v))
                    creature->state = CREATURE_STATE_IDLE;
                else
                    creature_leap_attack(copy, &to.v);
                copy->flags2 |= CREATURE2_NOT_COUNTED;
                own = (SpawnData *)ACTOR_DATA(copy);
                own->ai = &creature_split_ai_record;
                creature_live_count++;
            }
        }
    }
}
