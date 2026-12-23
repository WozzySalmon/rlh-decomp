/* actor_init 0x18b530: clears a fresh actor and fills it from its kind's record: position and matrix rows when given, 256 bytes of kind data copied to +0x168 (exactly as the original, which may read past the caller's template), kind, type (0 takes data+0x0c), serial, hooks, armour copy, health, animation record, model, child list, the kind's init hook and a body for animated kinds with flags 0xf0000000 (verified). */
#include "actor_create.h"
#include "gameplay.h"
#include "save.h"

/* This file's own gp-relative data: the serial counter, read and written off gp (verified: lw/sw -28264(gp)). */
OWN(0x410108, int actor_next_serial);

Actor *actor_init(Actor *actor, RwV3d *pos, RwMatrix *matrix, void *data, int kind, int type)
{
    ActorKindRecord *rec;
    ActorKindRecord *rec2;
    ActorKindRecord *rec3;
    AnimState *anim;
    RwV3d *d;
    RwV3d *e;
    RwV3d *f;
    RwV3d *g;

    memset(actor, 0, 0x2c0);
    if (actor_kinds[kind]->armor != 0)
        ACTOR_ARMOR(actor) = actor_pool_alloc();
    if (pos != 0) {
        d = &actor->pos;
        e = &actor->last_pos;
        d->x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        actor->flags |= ACTOR_MOVED;
        e->x = pos->x;
        e->y = pos->y;
        e->z = pos->z;
    }
    if (matrix != 0) {
        RwV3d *dr = &actor->right;
        RwV3d *du = &actor->up;
        RwV3d *df = &actor->forward;
        RwV3d *sr = &matrix->right;
        RwV3d *su = &matrix->up;
        RwV3d *sf = &matrix->at;

        dr->x = sr->x;
        dr->y = sr->y;
        dr->z = sr->z;
        du->x = su->x;
        du->y = su->y;
        du->z = su->z;
        df->x = sf->x;
        df->y = sf->y;
        df->z = sf->z;
    }
    if (data != 0) {
        memcpy(ACTOR_DATA(actor), data, 0x100);
        if (type == 0)
            type = *(int *)((char *)data + 0xc);
    }
    actor->kind = kind;
    rec = actor_kinds[kind];
    actor->serial = actor_next_serial;
    actor->type = type;
    actor->kind_record = rec;
    actor_next_serial = actor_next_serial + 1;
    actor->update = rec->update;
    actor->field_2c = -1;
    actor->message = rec->message;
    actor->free_hook = rec->free_hook;
    actor->field_c4 = rec->field_24;
    ACTOR_ATTACHED_CHILD(actor) = 0;
    actor->destroy = rec->destroy;
    actor->pre_update = 0;
    if (rec->armor != 0) {
        memcpy(ACTOR_ARMOR(actor), rec->armor, 0x40);
        ((ArmorSlot *)ACTOR_ARMOR(actor))->in_use = 1;
    }
    if (ACTOR_ARMOR(actor) != 0)
        ACTOR_HEALTH(actor) = ACTOR_ARMOR(actor)->max_health;
    else
        ACTOR_HEALTH(actor) = 1;
    ACTOR_HEALTH(actor) = ACTOR_HEALTH(actor) > 0 ? ACTOR_HEALTH(actor) : 1;
    rec2 = actor->kind_record;
    actor->flags = rec2->flags | 2;
    ACTOR_SPEED_RAMP(actor) = 1.0f;
    actor->class_flags = rec2->class_flags;
    actor->model = rec2->model;
    actor->field_100 = rec2->field_38;
    if (actor->model != 0)
        actor->anim = anim_pool_alloc();
    anim = actor->anim;
    if (anim != 0) {
        memset(anim, 0, 0x80);
        anim = actor->anim;
        anim->has_model_flag = 1;
        anim->rate = 1.0f;
        anim->root_scale = 1.0f;
    }
    if (actor->model != 0 && anim != 0)
        actor_change_model(actor, actor->model);
    rec3 = actor->kind_record;
    ACTOR_FIELD(actor, int, 0xb4) = 0x41;
    ACTOR_FIELD(actor, int, 0xa8) = 0;
    ACTOR_FIELD(actor, int, 0xac) = 0;
    ACTOR_FIELD(actor, int, 0xb0) = 0;
    if (rec3->init != 0)
        rec3->init(actor);
    ACTOR_FIELD(actor, int, 0x29c) = 0;
    ACTOR_FIELD(actor, int, 0x290) = 0;
    ACTOR_FIELD(actor, int, 0x294) = 0;
    ACTOR_FIELD(actor, int, 0x298) = 0;
    if (actor->anim != 0 && (actor_kinds[kind]->flags & 0xf0000000) != 0)
        actor_create_body(actor);
    ACTOR_FIELD(actor, int, 0x2a8) = 0x80808080;
    ACTOR_TINT_RATE(actor) = 0.1f;
    actor->fx_mode = 0;
    ACTOR_TINT_RISING(actor) = 0;
    ACTOR_FIELD(actor, int, 0x2ac) = 0;
    ACTOR_TINT_AMOUNT(actor) = 0.0f;
    return actor;
}
