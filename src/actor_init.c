/* actor_init 0x18b530: clears a fresh actor and fills it from its kind's record: position and matrix rows when given, 256 bytes of kind data copied to +0x168 (exactly as the original, which may read past the caller's template), kind, type (0 takes data+0x0c), serial, hooks, armour copy, health, animation record, model, child list, the kind's init hook and a body for animated kinds with flags 0xf0000000 (verified). */
#include "actor_create.h"
#include "gameplay.h"

void *memset(void *dst, int value, unsigned int size);

Actor *actor_init(Actor *actor, RwV3d *pos, RwMatrix *matrix, void *data, int kind, int type)
{
    ActorKindRecord *rec;
    ActorList *children;
    AnimState *anim;

    memset(actor, 0, 0x2c0);
    if (actor_kinds[kind]->armor != 0)
        ACTOR_ARMOR(actor) = actor_pool_alloc();
    if (pos != 0) {
        actor->pos.x = pos->x;
        actor->flags |= ACTOR_MOVED;
        actor->pos.y = pos->y;
        actor->pos.z = pos->z;
        actor->last_pos.x = pos->x;
        actor->last_pos.y = pos->y;
        actor->last_pos.z = pos->z;
    }
    if (matrix != 0) {
        actor->right.x = matrix->right.x;
        actor->right.y = matrix->right.y;
        actor->right.z = matrix->right.z;
        actor->body_pos.x = matrix->up.x;
        actor->body_pos.y = matrix->up.y;
        actor->body_pos.z = matrix->up.z;
        actor->forward.x = matrix->at.x;
        actor->forward.y = matrix->at.y;
        actor->forward.z = matrix->at.z;
    }
    if (data != 0) {
        long long *src = (long long *)data;
        long long *dst = (long long *)((char *)actor + 0x168);
        long long *end = src + 0x20;

        if ((((unsigned int)src | (unsigned int)dst) & 7) == 0) {
            do {
                long long a = src[0], b = src[1], c = src[2], d = src[3];
                dst[0] = a; dst[1] = b; dst[2] = c; dst[3] = d;
                src += 4;
                dst += 4;
            } while (src != end);
        } else {
            /* the original uses ldl/ldr pairs here: same bytes (inferred) */
            unsigned char *s = (unsigned char *)data;
            unsigned char *d = (unsigned char *)dst;
            int i;
            for (i = 0; i < 0x100; i++)
                d[i] = s[i];
        }
        if (type == 0)
            type = *(int *)((char *)data + 0xc);
    }
    actor->kind = kind;
    rec = actor_kinds[kind];
    actor->serial = actor_next_serial;
    actor_next_serial = actor_next_serial + 1;
    actor->type = type;
    actor->kind_record = rec;
    actor->pre_update = 0;
    actor->update = rec->update;
    actor->field_2c = -1;
    actor->message = rec->message;
    actor->free_hook = rec->free_hook;
    actor->field_c4 = rec->field_24;
    actor->destroy = rec->destroy;
    ACTOR_ATTACHED_CHILD(actor) = 0;
    if (rec->armor != 0) {
        /* the original copies with ldl/ldr pairs: the template may be unaligned for 8 bytes (inferred) */
        unsigned char *s = (unsigned char *)rec->armor;
        unsigned char *d = (unsigned char *)ACTOR_ARMOR(actor);
        int i;

        for (i = 0; i < 0x40; i++)
            d[i] = s[i];
        ((ArmorSlot *)ACTOR_ARMOR(actor))->in_use = 1;
    }
    if (ACTOR_ARMOR(actor) != 0)
        ACTOR_HEALTH(actor) = ACTOR_ARMOR(actor)->max_health;
    else
        ACTOR_HEALTH(actor) = 1;
    if (ACTOR_HEALTH(actor) <= 0)
        ACTOR_HEALTH(actor) = 1;
    rec = actor->kind_record;
    actor->flags = rec->flags | 2;
    actor->model = rec->model;
    ACTOR_SPEED_RAMP(actor) = 1.0f;
    actor->class_flags = rec->class_flags;
    actor->field_100 = rec->field_38;
    if (actor->model != 0)
        actor->anim = anim_pool_alloc();
    anim = actor->anim;
    if (anim != 0) {
        memset(anim, 0, 0x80);
        anim = actor->anim;
        anim->has_model_flag = 1;
        anim->root_scale = 1.0f;
        anim->rate = 1.0f;
    }
    if (actor->model != 0 && anim != 0)
        actor_change_model(actor, actor->model);
    rec = actor->kind_record;
    children = (ActorList *)&actor->children_head;
    children->link_offset = 0x41;
    children->count = 0;
    children->first = 0;
    children->last = 0;
    if (rec->init != 0)
        rec->init(actor);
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
