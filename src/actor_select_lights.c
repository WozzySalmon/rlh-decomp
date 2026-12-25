/* actor_select_lights 0x129618: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the vector to
 * the light is an inline subtraction, the setting of the query's kind sits in a do { } while (0), and the last loop
 * indexes each slot's four lights as an array).
 * Chooses the lights nearest an actor's model for the frame it is
 * about to draw. It searches for the Light actors (kind 17) around the model's bounding sphere, widened to at
 * least 15, and keeps the four best that are on, light models (word 7 bit 0) and do not exclude the actor: by the
 * actor's kind (words 34-37), its type (words 38-41) or its declaration (words 42-45). A light scores its squared
 * distance to the actor less the light's radius squared and the actor's bounding radius squared. It then sets up
 * the four shared light slots for the four best, and adds their intensity to the actor's tone (+0x18); kinds 5 to
 * 7 keep the best two in their data block (+0x94 and +0x98) for the shadow to follow.
 * The scoring arithmetic, the exclusion lists and the slots are verified from the disassembly; that the light's
 * +0x30 field is its radius is inferred (the port's lighting code reads it so). */
#include "light.h"
#include "actor_kind.h"
#include "attach.h"
#include "renderware.h"
#include "model.h"
#include "door.h"
#include "actor_update.h"
#include "water.h"

/* The skip lists of a Light actor's data block: the actor kinds (words 34-37),
 * actor types (words 38-41) and declaration indices (words 42-45) it does not
 * light; 0, 0 and -1 are empty (verified: the exclusion loop below). */
typedef struct LightSkip {
    int kinds[4];
    int types[4];
    int entities[4];
} LightSkip;

/* One of the four lights kept: the Light actor and its score, lower first. */
typedef struct LightNear {
    Actor *light;
    float score;
} LightNear;

/* Kinds 5 to 7 keep the two lights their shadow follows in their own data
 * block at +0x168: the best at +0x94 and the second at +0x98. A Light actor's
 * data has other fields there (its word 37 at +0x94); the two records only
 * share the offsets (verified: the stores below, and the port's shadow code). */
typedef struct LightFollow {
    char unknown_00[0x94];       /* +0x00..+0x93 the kind's own words before the two lights; not read through this view
                                  * (verified) */
    Actor *best;
    Actor *second;
} LightFollow;

/* The original's one 16-byte scratch slot: the vector to the light while the
 * lights are scored, then the light colour the slots are cleared with. */
typedef union LightScratch {
    RwV3d offset;
    RwRGBAReal colour;
} LightScratch;

/* o = a - b (a macro or inline of the original's; it is written out in several functions) */
static __inline__ void vec_sub(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

/* A LightSlot with its four lights (point, directional, spot, soft spot) as one array, as the last loop walks them (the
 * original's words need the array: verified). */
typedef struct SlotLights {
    void *light;
    void *lights[4];
    void *frame;
} SlotLights;

void actor_select_lights(Actor *self)
{
    AnimState *anim = self->anim;
    RpAtomic *atomic;
    float *sphere;
    LightNear near[4];
    ActorQuery query;
    LightData *data;
    RwV3d *from, *to;
    LightScratch scratch;
    Actor *cand;
    float radius, score, intensity, lit_radius;
    int prelit, excluded;
    int i, j;
    SlotLights *slots;

    if (!anim)
        return;
    if (!anim->clump)
        return;
    for (i = 0; i < 4; i++) {
        near[i].light = 0;
        near[i].score = 0.0f;
    }
    atomic = model_first_atomic(anim->clump);
    if (!atomic)
        return;
    sphere = rw_bounding_sphere_world(atomic);
    prelit = 0;
    if (atomic->geometry != 0 && self->kind != KIND_WATER)
        if (atomic->geometry->flags & 8)
            prelit = 1;   /* geometry flag 8: the model's lighting is baked in (inferred) */
    radius = 15.0f < sphere[3] ? sphere[3] : 15.0f;
    actor_query_init_ret(&query, (int)self, (RwV3d *)sphere, radius, 0.0f);
    do { actor_query_set_kind(&query, KIND_LIGHT); } while (0);
    while ((cand = actor_query_iterate(&query)) != 0) {
        LightSkip *skip;
        int *kinds, *types, *entities;

        data = (LightData *)(ACTOR_DATA(cand));
        skip = (LightSkip *)((char *)data + 0x88);
        kinds = skip->kinds;
        types = skip->types;
        entities = skip->entities;
        from = self->attach ? actor_target_position(self->attach) : &self->pos;
        to = cand->attach ? actor_target_position(cand->attach) : &cand->pos;
        vec_sub(&scratch.offset, from, to);
        score = scratch.offset.x * scratch.offset.x + scratch.offset.y * scratch.offset.y + scratch.offset.z * scratch.offset.z;
        score -= data->radius * data->radius + self->bounding_radius * self->bounding_radius;
        if (data->on == 0)
            continue;
        if ((data->flags ^ 1) & 1)
            continue;
        excluded = 0;
        for (i = 0; i < 4; i++) {
            if ((kinds[i] != 0 && self->kind == kinds[i])
                || (types[i] != 0 && self->type == types[i])
                || (entities[i] != -1 && actor_by_decl_index(entities[i]) == self)) {
                excluded = 1;
                break;
            }
        }
        if (prelit && kinds[3] == 0x30)   /* word 37 == 0x30: it does not light baked lighting */
            excluded = 1;
        if (excluded)
            continue;
        for (i = 0; i < 4; i++) {
            if (score < near[i].score) {
                if (i < 3)
                    memmove(&near[i + 1], &near[i], (3 - i) * sizeof(LightNear));
                near[i].light = cand;
                near[i].score = score;
                break;
            }
            /* an empty slot takes the light whatever its score (verified) */
            if (near[i].light == 0) {
                near[i].light = cand;
                near[i].score = score;
                break;
            }
        }
    }
    if ((unsigned int)(self->kind - KIND_PLAYER) < 3) {
        LightFollow *follow = (LightFollow *)(ACTOR_DATA(self));

        follow->best = near[0].light;
        follow->second = 0;
        for (i = 1; i < 4; i++) {
            if (near[4 - i].light != 0) {
                follow->second = near[i].light;
                break;
            }
        }
    }
    self->tone_a = 0.0f;
    slots = (SlotLights *)actor_light_slots;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            memset(&scratch, 0, sizeof(scratch));
            RpLightSetColor(slots[i].lights[j], &scratch.offset);
            ((RwObject *)slots[i].lights[j])->flags = 0;
        }
        slots[i].light = 0;
        if (near[i].light != 0) {
            LightData *ld;

            intensity = actor_light_slot_setup(i, near[i].light, self->tint);
            ld = (LightData *)(ACTOR_DATA(near[i].light));
            if (ld->type == 0x54) {   /* a directional light (actor_light_slot_setup's case 0x54) */
                self->tone_a += intensity;
            } else if (near[i].score < 0.0f) {
                /* inside the light's sphere: its share falls off with the radius squared */
                lit_radius = ld->radius;
                self->tone_a += intensity * -near[i].score / (lit_radius * lit_radius);
            }
        }
    }
}
