/* vermin_spawn 0x1435a8: makes one more vermin of a creature's swarm. The creature owns one of the four
 * groups (the first free one is taken if it has none); a group holds two vermin and makes a new one at
 * most every 10 s (spawn_time, in seconds from the update counter). The vermin (kind 8, type 0x3b,
 * model 0x7c) starts at a random spot within the creature's bounding radius, owned by the creature,
 * with a random orbit angle, a +-25 step, an orbit speed of the armour record's float +4 times the
 * creature's model scale (1 when that is not above 1e-6), and the orbit / dying / message hooks
 * (verified from the disassembly). */
#include "vermin.h"
#include "actor_create.h"
#include "attach.h"
#include "rand.h"
#include "screen.h"
#include "system.h"

/* the 0x40-byte data block actor_create copies into the new vermin's record (+0x168) */
typedef struct VerminSpawnData {
    int model_swap;              /* +0x00 0x7c */
    int word_04;                 /* +0x04 -1 */
    char unknown_08[0x04];
    int type;                    /* +0x0c 0x3b */
    char unknown_10[0x04];
    int word_14;                 /* +0x14 2 */
    unsigned int max_health;     /* +0x18 25 */
    int word_1c;                 /* +0x1c 0 */
    float timer;                 /* +0x20 0 */
    Actor *owner_creature;       /* +0x24 */
    float orbit_angle;           /* +0x28 random 0 to 360 */
    float orbit_step;            /* +0x2c +-25 */
    float speed;                 /* +0x30 */
    float scale;                 /* +0x34 */
    float word_38;               /* +0x38 0 */
    char unknown_3c[0x04];
} VerminSpawnData;

void vermin_spawn(Actor *creature)
{
    int index = vermin_group_find(creature);
    VerminGroup *group;
    Actor **slot;
    int which;
    float now, last;
    RwV3d pos, offset;
    RwV3d *p;
    float scale;
    VerminSpawnData block;
    VerminSpawnData *data = &block;   /* a pointer, as the original keeps (it saves s4 too; the frame is read past the block by actor_init's 256-byte copy) */
    Actor *vermin;
    RwMatrix *matrix;

    if (index == VERMIN_GROUP_COUNT) {
        index = 0;
        if (vermin_groups[0].owner != 0) {
            index = 1;
            while (index < VERMIN_GROUP_COUNT && vermin_groups[index].owner != 0)
                index++;
        }
        if (index == VERMIN_GROUP_COUNT)
            return;
        memset(&vermin_groups[index], 0, sizeof(VerminGroup));
        vermin_groups[index].owner = creature;
    }
    group = &vermin_groups[index];

    which = 0;
    slot = &group->slots[0].actor;
    if (*slot != 0) {
        which = 1;
        slot += 2;
        while (which < 2 && *slot != 0) {
            which++;
            slot += 2;
        }
    }
    if (which == 2)
        return;

    now = (float)update_counter * 0.033333335f;
    if (now == 0.0f)
        now = 0.033333335f;
    last = group->spawn_time;
    if (last != 0.0f && now - last < 10.0f)
        return;
    group->spawn_time = now;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    pos = *p;
    offset.x = creature->bounding_radius * rand_bell();
    offset.z = creature->bounding_radius * rand_bell();
    offset.y = 0.0f;
    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    memset(data, 0, sizeof(block));
    data->model_swap = 0x7c;
    data->type = 0x3b;
    data->word_04 = -1;
    data->word_14 = 2;
    data->max_health = 25;
    data->word_1c = 0;
    data->timer = 0.0f;
    data->owner_creature = creature;
    data->orbit_angle = rand_float_range(0.0f, 360.0f);
    data->orbit_step = rand_bell() > 0.0f ? 25.0f : -25.0f;
    scale = 1.0f;
    if (dpcmp(fptodp(creature->model_scale), 1e-6) > 0)
        scale = creature->model_scale;
    data->speed = ACTOR_ARMOR(creature)->field_04 * scale;
    data->scale = scale;
    group->count++;
    data->word_38 = 0.0f;
    matrix = creature->attach ? path_point_position(creature->attach) : (RwMatrix *)&creature->right;
    vermin = actor_create(8, 0x3b, &pos, matrix, data, (int)creature, 0);
    *slot = vermin;
    vermin->flags |= 2;
    actor_change_model(vermin, data->model_swap);
    vermin = *slot;
    vermin->update = vermin_state_orbit;
    vermin->destroy = vermin_state_dying;
    vermin->message = (int (*)(Actor *, Actor *, int, int, void *))vermin_orbit_message;
    vermin->free_hook = 0;
}
