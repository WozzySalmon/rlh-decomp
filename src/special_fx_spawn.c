/* special_fx_spawn 0x1d4928: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Creates a special-fx actor (kind 0x4d) at a position and matrix with a 0x44-byte data record (model, mode,
 * duration = the float argument, source actor), gives it its model, looks up its kind 1 and kind 4 entries in the
 * model's table (slots 6 and 7) and returns the actor (verified from the words; the field roles are inferred). */
#include "special_fx.h"
#include "actor_kind.h"
#include "ammo.h"         /* its prototype */
#include "actor_create.h"
#include "gameplay.h"
#include "system.h"

Actor *special_fx_spawn(float scale, int fx_b, int fx_a, RwV3d *position, RwV3d *matrix, Actor *source)
{
    SpecialFxData data;
    Actor *actor;
    SpecialFxData *d;

    memset(&data, 0, sizeof(data));
    data.model = fx_a;
    data.world_section = -1;
    data.duration = scale;
    data.mode = fx_b;
    data.source = source;
    data.unknown_0c = 0;
    data.unknown_08 = 0;
    data.age = 0.0f;
    actor = actor_create(KIND_SPECIAL_FX, 0, position, (RwMatrix *)matrix, &data, 0, 0);
    actor_change_model(actor, data.model);
    d = SPECIAL_FX(actor);
    d->slot[6] = special_fx_table_find((int *)actor->anim, 1, 0);
    d->slot[7] = special_fx_table_find((int *)actor->anim, 4, 0);
    return actor;
}
