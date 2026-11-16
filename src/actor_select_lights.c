/* actor_select_lights 0x129618: chooses the lights nearest an actor's model
 * for the frame it is about to draw. It searches for the Light actors (kind
 * 17) around the model's bounding sphere, widened to at least 15, and keeps
 * the four best that are on, light models (word 7 bit 0) and do not exclude
 * the actor: by the actor's kind (words 34-37), its type (words 38-41) or its
 * declaration (words 42-45). A light scores its squared distance to the actor
 * less the light's radius squared and the actor's bounding radius squared.
 * It then sets up the four shared light slots for the four best, and adds
 * their intensity to the actor's tone (+0x18); kinds 5 to 7 keep the best two
 * in their data block (+0x94 and +0x98) for the shadow to follow.
 * The scoring arithmetic, the exclusion lists and the slots are verified from
 * the disassembly; that the light's +0x30 field is its radius is inferred (the
 * port's lighting code reads it so). */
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
    char unknown_00[0x94];
    Actor *best;
    Actor *second;
} LightFollow;

/* The original's one 16-byte scratch slot: the vector to the light while the
 * lights are scored, then the light colour the slots are cleared with. */
typedef union LightScratch {
    RwV3d offset;
    RwRGBAReal colour;
} LightScratch;

void actor_select_lights(Actor *self)
{
    AnimState *anim = self->anim;
    RpAtomic *atomic;
    float *sphere;
    LightNear near[4];
    ActorQuery query;
    LightData *data;
    LightSkip *skip;
    RwV3d *from, *to;
    LightScratch scratch;
    Actor *cand;
    void **light;
    float radius, score, intensity, lit_radius;
    int prelit, excluded;
    int i, next, j;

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
        prelit = (atomic->geometry->flags & 8) != 0;   /* geometry flag 8: the model's lighting is baked in (inferred) */
    radius = 15.0f;
    if (radius < sphere[3])
        radius = sphere[3];
    actor_query_init_ret(&query, (int)self, (RwV3d *)sphere, radius, 0.0f);
    actor_query_set_kind(&query, KIND_LIGHT);
    while ((cand = actor_query_iterate(&query)) != 0) {
        data = (LightData *)(ACTOR_DATA(cand));
        from = self->attach ? actor_target_position(self->attach) : &self->pos;
        to = cand->attach ? actor_target_position(cand->attach) : &cand->pos;
        scratch.offset.x = from->x - to->x;
        scratch.offset.y = from->y - to->y;
        scratch.offset.z = from->z - to->z;
        score = scratch.offset.x * scratch.offset.x + scratch.offset.y * scratch.offset.y
                + scratch.offset.z * scratch.offset.z
                - (data->radius * data->radius + self->bounding_radius * self->bounding_radius);
        if (data->on == 0)
            continue;
        if ((data->flags & 1) == 0)
            continue;
        skip = (LightSkip *)((char *)data + 0x88);
        excluded = 0;
        for (i = 0; i < 4; i++) {
            if (skip->kinds[i] != 0 && skip->kinds[i] == self->kind) {
                excluded = 1;
                break;
            }
            if (skip->types[i] != 0 && skip->types[i] == self->type) {
                excluded = 1;
                break;
            }
            if (skip->entities[i] != -1 && actor_by_decl_index(skip->entities[i]) == self) {
                excluded = 1;
                break;
            }
        }
        if (prelit && data->exclude_word37 == 0x30)   /* word 37 == 0x30: it does not light baked lighting */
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
        if (near[3].light != 0) {
            follow->second = near[1].light;
        } else {
            /* a partly filled list: the original looks from the far end for the
             * last light kept but stores the entry at its own index (verified) */
            for (i = 1; i < 4; i++) {
                if (near[4 - i].light != 0)
                    break;
            }
            if (i < 4)
                follow->second = near[i].light;
        }
    }
    self->tone_a = 0.0f;
    for (i = 0; i < 4; i = next) {
        next = i + 1;
        light = (void **)((char *)actor_light_slots + i * 24 + 4);
        for (j = 3; j >= 0; j--) {
            memset(&scratch, 0, sizeof(scratch));
            RpLightSetColor(*light, &scratch.offset);
            ((RwObject *)*light)->flags = 0;
            light++;
        }
        actor_light_slots[i].light = 0;
        if (near[i].light != 0) {
            intensity = actor_light_slot_setup(i, near[i].light, self->tint);
            data = (LightData *)((char *)near[i].light + 0x168);
            if (data->type == 0x54) {   /* the directional light (actor_light_slot_setup's case 0x54) */
                self->tone_a += intensity;
            } else if (near[i].score < 0.0f) {
                /* inside the light's sphere: its share falls off with the radius squared */
                lit_radius = data->radius;
                self->tone_a += intensity * -near[i].score / (lit_radius * lit_radius);
            }
        }
    }
}
