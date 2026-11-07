/* actor_spawn_gibs 0x18d650: makes one gib actor (kind 0x3b) at `pos` with a random chunk model, launch velocity `velocity`, a random spin and speed scale; it takes the source's matrix (its attachment's, when it has one), tint and model scale; returns it (verified). */
#include "gib.h"
#include "attach.h"
#include "actor_create.h"
#include "gameplay.h"
#include "model.h"
#include "rand.h"
#include "system.h"

Actor *actor_spawn_gibs(float scale, Actor *source, RwV3d *pos, RwV3d *velocity, int a3)
{
    GibData record;
    RwMatrix matrix;
    RwMatrix *from;
    Actor *gib;
    GibData *data;
    int model;

    if (source->flags2 & 0x40)
        model = rand_int_range(0, 8) + 0x95;
    else
        model = rand_int_range(0, 8) + 0x9e;
    if (source->attach)
        from = path_point_position(source->attach);
    else
        from = (RwMatrix *)&source->right;
    matrix = *from;
    memset(&record, 0, 0x100);
    record.model = model;
    record.field_04 = -1;
    record.field_0c = 0;
    record.field_08 = 0;
    record.spin = rand_float_range(-15.0f, 15.0f);
    record.field_14 = 0.5f;
    record.field_28 = 0;
    record.speed_scale = rand_bell() + 1.0f;
    record.velocity.x = velocity->x;
    record.velocity.y = velocity->y;
    record.velocity.z = velocity->z;
    record.field_34 = a3;
    record.field_3c = 2;
    record.field_38 = 1.0f;
    record.gravity = 9.8f;
    record.field_40 = 0;
    gib = actor_create(0x3b, 0, pos, &matrix, &record, 0, 0);
    actor_change_model(gib, record.model);
    data = GIB_DATA(gib);
    data->material = model_first_material(source->anim->clump);
    data->field_48 = 0.1f;
    data->fade_rate = -data->field_48 / data->field_38;
    gib->tint = source->tint;
    gib->model_scale = scale;
    return gib;
}
