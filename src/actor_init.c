/* actor_init 0x18b530: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since a final tied asm on r1 after the serial store raised the kind-record store's priority over the global serial store).
 * Clears a fresh actor and fills it from its kind's record: position and matrix rows when
 * given, 256 bytes of kind data copied to +0x168 (exactly as the original, which may read past the caller's
 * template), kind, type (0 takes data+0x0c), serial, hooks, armour copy, health, animation record, model, child
 * list, the kind's init hook and a body for animated kinds with flags 0xf0000000 (verified). */
#include "rlh.h"
OWN(0x410108, int actor_next_serial);
#include "actor_create.h"
#include "gameplay.h"
#include "save.h"

Actor *actor_init(Actor *actor, RwV3d *pos, RwMatrix *matrix, void *data, int kind, int type)
{
    ActorList *children;
    AnimState *anim;

    memset(actor, 0, 0x2c0);
    if (actor_kinds[kind]->armor != 0)
        ACTOR_ARMOR(actor) = actor_pool_alloc();
    if (pos != 0) {
        RwV3d *dp = &actor->pos;
        RwV3d *lp = &actor->last_pos;

        dp->x = pos->x;
        actor->flags |= ACTOR_MOVED;
        dp->y = pos->y;
        dp->z = pos->z;
        lp->x = pos->x;
        lp->y = pos->y;
        lp->z = pos->z;
    }
    if (matrix != 0) {
        RwV3d *dr = &actor->right, *du = &actor->up, *df = &actor->forward;
        RwV3d *sr = &matrix->right, *su = &matrix->up, *sf = &matrix->at;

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
    {
        ActorKindRecord *r1 = actor_kinds[kind];
        struct ActorArmor *armor;
        register int message asm("$4");
        int field24;
        int serial;
        register int m asm("$6");
        void (*destroy)(Actor *);
        void (*free_hook)(Actor *);
        asm("" : "=&r"(r1) : "0"(r1)); /* nudge: priority */
        asm("" : "=&r"(r1) : "0"(r1)); /* nudge: priority */

        serial = actor_next_serial;
        actor->serial = serial;
        serial = serial + 1;
        armor = r1->armor;
        asm("" : "=&r"(serial) : "0"(serial), "r"(armor)); /* nudge */
        m = -1;
        asm("" : "=&r"(m) : "0"(m)); /* nudge */
        actor->type = type;
        actor->kind_record = r1;
        *(void (*volatile *)(Actor *))&actor->pre_update = 0;
        actor_next_serial = serial;
        asm("" : "=&r"(r1) : "0"(r1)); /* nudge */
        asm volatile("" ::: "memory");
        asm volatile("" ::: "memory");
        message = r1->message;
        asm volatile("" ::: "memory");
        asm volatile("" ::: "memory");
        field24 = r1->field_24;
        actor->update = r1->update;
        actor->field_2c = m;
        free_hook = r1->free_hook;
        actor->message = message;
        actor->free_hook = free_hook;
        actor->field_c4 = field24;
        destroy = r1->destroy;
        ACTOR_ATTACHED_CHILD(actor) = 0;
        actor->destroy = destroy;
        if (armor != 0) {
            memcpy(ACTOR_ARMOR(actor), armor, 0x40);
            ((ArmorSlot *)ACTOR_ARMOR(actor))->in_use = 1;
        }
    }
    if (ACTOR_ARMOR(actor) != 0)
        ACTOR_HEALTH(actor) = ACTOR_ARMOR(actor)->max_health;
    else
        ACTOR_HEALTH(actor) = 1;
    ACTOR_HEALTH(actor) = ACTOR_HEALTH(actor) > 0 ? ACTOR_HEALTH(actor) : 1;
    {
        ActorKindRecord *r2 = actor->kind_record;

    actor->flags = r2->flags | 2;
    actor->class_flags = r2->class_flags;
    *(void **)&actor->model = *(void **)&r2->model; /* read as a pointer: the original orders it so (nudge) */
    ACTOR_SPEED_RAMP(actor) = 1.0f;
    actor->field_100 = r2->field_38;
    }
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
    {
        ActorKindRecord *r3 = actor->kind_record;
    ((ActorList *)&actor->children_head)->link_offset = 0x41;
    actor->children_head = 0;
    actor->first_child = 0;
    ((ActorList *)&actor->children_head)->last = 0;
    if (r3->init != 0)
        r3->init(actor);
    }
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
