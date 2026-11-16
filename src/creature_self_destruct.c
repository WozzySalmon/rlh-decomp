/* creature_self_destruct 0x11cba0: the creature blows up. Turns off its
 * gravity and tells its target (message 0x4a); takes the next of 16 fade
 * records (the old user of that slot is let go), sized by its pose's
 * height x 1.5; makes the blast actor (kind 0x19) at its position and
 * matrix; the floor below (10 units) goes into the record; plays sound 243;
 * then, with an effect id in death_effect, starts that effect (the fade
 * rate doubled), else spawns an explosion half a unit below it. */
#include "creature.h"
#include "actor_kind.h"
#include "maths.h"
#include "collision.h"

void creature_self_destruct(Creature *creature)
{
    /* One frame laid out as the original's (544 bytes): actor_create reads
     * past the 52-byte BlastData into what follows it, which holds nothing
     * yet. */
    struct {
        RwV3d pmin; float pad_min;      /* sp+16 */
        RwV3d pmax; float pad_max;      /* sp+32 */
        RwV3d pos; float pad_pos;       /* sp+48 */
        RwMatrix matrix;                /* sp+64 */
        BlastData data;                 /* sp+128 */
        char pad_data[12];
        RwV3d floor_at; float pad_floor;   /* sp+192 */
        RwV3d v1; float pad_v1;
        RwV3d v2; float pad_v2;
        RwV3d v3; float pad_v3;
        RwV3d blast_pos; float pad_blast;
        char pad_frame[112];            /* keeps the saved registers above the 256 bytes actor_create reads, as in the original */
    } L;
    DeadFade *fade;
    Actor *blast;
    float height, radius;
    int slot;
    RwV3d *src;
    Creature *old;

    actor_disable_gravity((Actor *)creature);
    creature->held[4] = 0;
    if (creature->target)
        actor_send_message(creature->target, (Actor *)creature, 0x4a, 0, 0);
    slot = creature_blast_next;
    old = (Creature *)creature_blast_slots[slot].active;
    if (old) {
        old->partner = 0;
        old->flags &= ~0x1000000;
    }
    creature->partner = (int *)&creature_blast_slots[slot];
    anim_pose_bounds(creature->anim, &L.pmin, &L.pmax);
    height = (L.pmax.y - L.pmin.y) * 1.5f;
    src = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    __asm__ __volatile__("" : : "m"(L.pad_frame));
    L.pos = *src;
    actor_joint_world_position((Actor *)creature, 1094, &L.pos);
    L.matrix = *(RwMatrix *)(creature->attach ? (void *)path_point_position(creature->attach) : (void *)&creature->back_axis);
    memset(&L.data, 0, 52);
    L.data.section = ACTOR_WORLD_SECTION(creature);
    L.data.word_0c = 99;
    L.data.word_14 = 0x131234;
    L.data.word_18 = 255;
    L.data.word_2c = 0x3ada740e;
    L.data.word_20 = 0.1f;
    L.data.word_28 = 1.0f;
    L.data.word_30 = 1.0f;
    blast = actor_create(KIND_FOOTPRINT_PUDDLE, 99, &L.pos, &L.matrix, &L.data, 0, 0);
    fade = (DeadFade *)creature->partner;
    radius = ACTOR_FIELD(creature, float, 0x130);
    fade->depth = height;
    fade->rate = 0.015f;
    fade->progress = 0;
    fade->active = (int)creature;
    blast->flags &= ~8;
    L.floor_at = L.pos;
    fade->base_y = collision_floor_height_below(&L.floor_at, 0, 10.0f);
    fade->actor = blast;
    actor_play_sound(243, (Actor *)creature, 0, 0.0f, 0.0f, 0);
    ACTOR_FIELD(blast, float, 0x190) = radius;
    creature_blast_next = (creature_blast_next + 1) % 16;
    if (creature->death_effect) {
        fade->rate = fade->rate + fade->rate;
        effect_start((Actor *)creature, creature->death_effect, 0.0f, (RwV3d *)&L.pos, 0, 0);
    } else {
        L.v1.x = 0; L.v1.y = 0.33333334f; L.v1.z = 0;
        L.v2.x = 0; L.v2.y = 0.1f; L.v2.z = 0;
        L.v3.x = 0; L.v3.y = 1.0f; L.v3.z = 0;
        src = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        L.blast_pos.x = src->x;
        L.blast_pos.y = src->y - 0.5f;
        L.blast_pos.z = src->z;
        explosion_spawn(radius, 2.25f, 5.5f, &L.blast_pos, 4, &L.v1, &L.v2, 0xc0280505, 0x80280505, &L.v3, 0, 0);
    }
}
