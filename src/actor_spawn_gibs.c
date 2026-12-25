/* actor_spawn_gibs 0x18d650: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the matrix copy is
 * eight 8-byte words, the record fields are stored through a pointer to the record in the original's order, and
 * the velocity stores come after the other fields).
 * Makes one gib actor (kind 0x3b) at `pos` with a random chunk model, launch velocity `velocity`, a random spin
 * and speed scale; it takes the source's matrix (its attachment's, when it has one), tint and model scale; returns
 * it (verified). */
#include "gib.h"
#include "actor_kind.h"
#include "attach.h"
#include "actor_create.h"
#include "gameplay.h"
#include "model.h"
#include "rand.h"
#include "system.h"

Actor *actor_spawn_gibs(Actor *source, RwV3d *pos, RwV3d *velocity, float scale, int a3)
{
    RwMatrix matrix;
    GibData record;
    RwMatrix *from;
    Actor *gib;
    GibData *rec;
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
    /* the original copies the matrix as eight 8-byte words (a 64-byte RwMatrix) */
    {
        unsigned long long *dst = (unsigned long long *)&matrix;
        unsigned long long *src = (unsigned long long *)from;

        dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; dst[3] = src[3];
        dst[4] = src[4]; dst[5] = src[5]; dst[6] = src[6]; dst[7] = src[7];
    }
    memset(&record, 0, 0x100);
    rec = &record;
    /* the stores below are in the original's order */
    rec->section = -1;
    record.model = model;
    rec->template_type = 0;
    rec->field_08 = 0;
    rec->spin = rand_float_range(-15.0f, 15.0f);
    rec->bounce = 0.5f;
    rec->field_28 = 0;
    rec->time_left = rand_bell() + 1.0f;
    rec->colour = a3;
    rec->trail_rate = 2;
    rec->trail_life = 1.0f;
    rec->gravity = 9.8f;
    rec->velocity.x = velocity->x;
    rec->velocity.y = velocity->y;
    rec->velocity.z = velocity->z;
    rec->linked = 0;
    gib = actor_create(KIND_SHRAPNEL, 0, pos, &matrix, rec, 0, 0);
    actor_change_model(gib, record.model);
    data = GIB_DATA(gib);
    data->material = model_first_material(source->anim->clump);
    data->trail_size = 0.1f;
    data->trail_growth = -data->trail_size / data->trail_life;
    gib->tint = source->tint;
    gib->model_scale = scale;
    return gib;
}
