/* actor_select_lights 0x129618: NO MATCH (match_check.py, 2026-11-24: 21 words differ, ours 302 words, original
 * 302; replays: gate.py swap, see the commit). Chooses the lights nearest an actor's model for the frame it is
 * about to draw. It searches for the Light actors (kind 17) around the model's bounding sphere, widened to at
 * least 15, and keeps the four best that are on, light models (word 7 bit 0) and do not exclude the actor: by the
 * actor's kind (words 34-37), its type (words 38-41) or its declaration (words 42-45). A light scores its squared
 * distance to the actor less the light's radius squared and the actor's bounding radius squared. It then sets up
 * the four shared light slots for the four best, and adds their intensity to the actor's tone (+0x18); kinds 5 to
 * 7 keep the best two in their data block (+0x94 and +0x98) for the shadow to follow.
 * The scoring arithmetic, the exclusion lists and the slots are verified from the disassembly; that the light's
 * +0x30 field is its radius is inferred (the port's lighting code reads it so).
 *
 * What the original's shape needed (each verified by match_check):
 * - the three skip lists as pointers set at the top of the loop body, tested in one condition joined by || with
 *   the actor's field on the left (one shared "excluded" block, as the original's);
 * - the vector to the light in three float locals, stored to the scratch after all six loads;
 * - the score in two statements (the sum of squares, then less the two radii squared);
 * - prelit set by an if; the 15 minimum as one ?: ; word 37 read as the fourth kind slot (kinds[3]);
 * - the follow-light search as one for loop that stores and breaks;
 * - the final slot loop with a named `slots` base, `step = 24`, block-local `ld` and DEBUG_STUB() (gets s7/s8,
 *   the madd/mult slot addressing, a0, plain bc1f and the 302-word length).
 * Still different (open): +0xec call delay slot swap (2 words), three instructions of the score's scheduling at
 * +0x19c (the original loads the on flag earlier), and 0.0f hoisted into $f20 instead of mtc1 zero,$f0 in the
 * tone falloff check (with a matching .p2align 3 nop at +0x434). */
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
    RwV3d *from, *to;
    LightScratch scratch;
    Actor *cand;
    void **light;
    float radius, score, intensity, lit_radius;
    int prelit, excluded;
    int i, j;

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
    actor_query_set_kind(&query, KIND_LIGHT);
    while ((cand = actor_query_iterate(&query)) != 0) {
        LightSkip *skip;
        int *kinds, *types, *entities;
        float dx, dy, dz;

        data = (LightData *)(ACTOR_DATA(cand));
        skip = (LightSkip *)((char *)data + 0x88);
        kinds = skip->kinds;
        types = skip->types;
        entities = skip->entities;
        from = self->attach ? actor_target_position(self->attach) : &self->pos;
        to = cand->attach ? actor_target_position(cand->attach) : &cand->pos;
        dx = from->x - to->x;
        dy = from->y - to->y;
        dz = from->z - to->z;
        scratch.offset.x = dx;
        scratch.offset.y = dy;
        scratch.offset.z = dz;
        score = dx * dx + dy * dy + dz * dz;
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
    /* nudge: named `slots` base and `step = 24` stride keep 0x54 hoisted in s8,
     * actor_light_slots in s7, and the original madd/mult slot addressing;
     * block-local `ld` puts the LightData pointer in a0 (plain bc1f); DEBUG_STUB()
     * aligns the tail to 302 words. */
    {
        LightSlot *slots = actor_light_slots;
        int step = 24;

        for (i = 0; i < 4; i++) {
            light = (void **)((char *)&actor_light_slots[0].point + i * step);
            for (j = 0; j < 4; j++) {
                memset(&scratch, 0, sizeof(scratch));
                RpLightSetColor(*light, &scratch.offset);
                ((RwObject *)*light)->flags = 0;
                light++;
            }
            DEBUG_STUB();
            slots[i].light = 0;
            if (near[i].light != 0) {
                LightData *ld;
                intensity = actor_light_slot_setup(i, near[i].light, self->tint);
                ld = (LightData *)((char *)near[i].light + 0x168);
                if (ld->type == 0x54) {   /* directional light (actor_light_slot_setup's case 0x54) */
                    self->tone_a += intensity;
                } else if (near[i].score < 0.0f) {
                    /* inside the light's sphere: its share falls off with the radius squared */
                    lit_radius = ld->radius;
                    self->tone_a += intensity * -near[i].score / (lit_radius * lit_radius);
                }
            }
        }
    }
}
