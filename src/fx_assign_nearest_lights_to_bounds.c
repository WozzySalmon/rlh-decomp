/* fx_assign_nearest_lights_to_bounds 0x188cb0: byte for byte the original's (match_check.py: MATCH, 2026-11-23).
 * Fills the four shared light slots for the world's bounding box: it searches the Light actors (kind 17) around
 * the box's centre within half its diagonal, keeps the four nearest ones that are on, light models (word 7 bit 0)
 * and do not skip the room ambient (the skip list's word 37 not 0x30), then clears each slot's four RenderWare
 * lights and sets the slot up from the light it kept. The scoring, the skip tests and the slot walk are verified
 * from the words; the union of the search vector and the clearing colour is the original's (both at sp+0xa0). */
#include "light.h"
#include "actor_kind.h"
#include "attach.h"
#include "renderware.h"
#include "actor_update.h"
#include "water.h"
#include "system.h"

/* One of the four lights kept: the Light actor and its score (the squared distance from the box's centre), lower
 * first (verified: the comparison, the insert and the memmove below). */
typedef struct LitNear {
    Actor *light;                /* +0x00 the Light actor */
    float score;                 /* +0x04 its squared distance from the box's centre */
} LitNear;

/* The Light actor's four skip kinds, the words from its data block +0x88: the actor kinds it does not light. The
 * fourth (word 37, +0x94) at 0x30 also skips the room ambient's multiply (verified: actor_select_lights' list and
 * the test below). */
typedef struct LitSkip {
    int kinds[4];                /* +0x00 the four skip kinds, -1... (see actor_select_lights) */
} LitSkip;

/* The original's one 16-byte scratch slot at sp+0xa0: the vector to the light while the lights are scored, then
 * the colour the slots are cleared with (verified: the stores through it and the memset). */
typedef union LitScratch {
    RwV3d offset;
    RwRGBAReal colour;
} LitScratch;

void fx_assign_nearest_lights_to_bounds(RpWorld *world)
{
    RwBBox *box = &world->bounding_box;
    float radius;
    RwV3d centre;
    RwV3d reach;
    LitNear near[4];
    ActorQuery query;
    LitScratch scratch;
    LitSkip *skip;
    LightData *data;
    RwV3d *mid;
    RwV3d *from;
    RwObject *obj;
    Actor *cand;
    float score;
    float dx, dy, dz;
    int i, j;
    short lit;
    int on;

    /* nudge: the add, scale and subtract each in its own do { } while (0), as RenderWare's RwV3dAdd, RwV3dScale
     * and RwV3dSub macros are written */
    do {
        centre.x = box->sup.x + box->inf.x;
        centre.y = box->sup.y + box->inf.y;
        centre.z = box->sup.z + box->inf.z;
    } while (0);
    do {
        centre.x *= 0.5f;
        centre.y *= 0.5f;
        centre.z *= 0.5f;
    } while (0);
    do {
        reach.x = box->sup.x - centre.x;
        reach.y = box->sup.y - centre.y;
        reach.z = box->sup.z - centre.z;
    } while (0);
    radius = RwV3dLength(&reach);
    for (i = 0; i < 4; i++) {
        near[i].light = 0;
        near[i].score = 0.0f;
    }
    actor_query_init_ret(&query, 0, &centre, radius, 0.0f);
    actor_query_set_kind(&query, KIND_LIGHT);
    while ((cand = actor_query_iterate(&query)) != 0) {
        data = (LightData *)(ACTOR_DATA(cand));
        skip = (LitSkip *)((char *)data + (int)&((LightData *)0)->exclude_kinds[0]);
        mid = &centre;
        from = cand->attach ? actor_target_position(cand->attach) : &cand->pos;
        on = data->on;
        dx = mid->x - from->x;
        dy = mid->y - from->y;
        dz = mid->z - from->z;
        score = dx * dx + dy * dy + dz * dz;
        scratch.offset.x = dx;
        scratch.offset.y = dy;
        scratch.offset.z = dz;
        if (on == 0)
            continue;
        lit = (!(data->flags & 1));
        if (lit)
            continue;
        if (*(int *)((char *)skip + (int)&((LightData *)0)->exclude_word37 - 0x88) == KIND_BIOGROWTH)
            lit = 1;
        if (lit)
            continue;
        for (i = 0; i < 4; i++) {
            if (score < near[i].score) {
                if (i < 3)
                    memmove(&near[i + 1], &near[i], (3 - i) * sizeof(LitNear));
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
    for (i = 0; i < 4; i++) {
        /* nudge: hoists actor_light_slots into s7 so the inner loop uses madd */
        LightSlot *s = actor_light_slots;
        for (j = 0; j < 4; j++) {
            memset(&scratch, 0, sizeof(scratch));
            RpLightSetColor((&actor_light_slots[i].point)[j], &scratch.offset);
            obj = (RwObject *)(&actor_light_slots[i].point)[j];
            obj->flags = 0;
        }
        s[i].light = 0;
        if (near[i].light != 0)
            actor_light_slot_setup(i, near[i].light, 0xffffffff);
    }
}
